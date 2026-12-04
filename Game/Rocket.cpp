#include "stdafx.h"
#include "Rocket.h"
#include "Player.h"
#include "EffectManager.h"
#include "SoundList.h"
#include "MathUtil.h"
#include "ObjectNames.h"

namespace
{
	const char* const MODEL_PATH = "Assets/modelData/Rocket.tkm";
	const float START_SPEED = 450.0f;
	const float MAX_SPEED = 1100.0f;
	const float ACCELERATION = 1400.0f;
	const float RANGE = 3500.0f;
	const float HIT_RADIUS = 15.0f;
	const float TAIL_OFFSET = 42.0f;
	const float SMOKE_INTERVAL = 0.06f;
	const float EXPLOSION_SCALE = 0.8f;
	const float EXPLODE_RADIUS = 200.0f;
	const float EXPLODE_MIN_RATE = 0.4f;
	const float PLAYER_AIM_HEIGHT = 100.0f;
	const float SIGHT_START_BACK = 20.0f;
	const float SIGHT_END_MARGIN = 40.0f;
	const float WALL_BACK = 10.0f;
	const float SPIN_SPEED = 540.0f;
	const Vector3 LIGHT_COLOR = { 4.0f, 1.8f, 0.5f };
	const float LIGHT_RANGE = 380.0f;
	const float LIGHT_POW = 1.5f;
	const float LIGHT_FLICKER = 0.25f;
	const float EXPLODE_VOLUME = 1.0f;
	const float EXPLODE_SOUND_RANGE = 4500.0f;
	const float OPPOSITE_DOT = -0.999f;
	const char* const FLAME_MODEL_PATH = "Assets/modelData/FxFireball.tkm";
	const char* const FLAME_SHADER_PATH = "Assets/shader/FxGlow.fx";
	const Vector3 FLAME_COLOR = { 1.0f, 0.62f, 0.22f };
	const float FLAME_SIZE = 40.0f;
	const float FLAME_FLICKER = 0.25f;
	const float FLAME_BACK = 48.0f;
	const float PLATE_SIZE = 20.0f;

	float Random01()
	{
		return static_cast<float>(rand()) / RAND_MAX;
	}
}

Rocket::Rocket()
{
}

Rocket::~Rocket()
{
}

void Rocket::Init(const Vector3& position, const Vector3& direction, int damage)
{
	m_position = position;
	m_direction = direction;
	m_direction.Normalize();
	m_damage = damage;
}

bool Rocket::Start()
{
	m_player = FindGO<Player>(ObjectName::PLAYER);
	m_model.Init(MODEL_PATH);
	m_model.SetShadowCasterFlag(false);
	m_model.SetPosition(m_position);
	m_model.Update();
	ModelInitData flameData;
	flameData.m_tkmFilePath = FLAME_MODEL_PATH;
	flameData.m_fxFilePath = FLAME_SHADER_PATH;
	flameData.m_vsEntryPointFunc = "VSMain";
	flameData.m_psEntryPointFunc = "PSMain";
	flameData.m_expandConstantBuffer = &m_flameColor;
	flameData.m_expandConstantBufferSize = sizeof(m_flameColor);
	flameData.m_alphaBlendMode = AlphaBlendMode_Add;
	flameData.m_isDepthWrite = false;
	flameData.m_cullMode = D3D12_CULL_MODE_NONE;
	m_flame.Init(flameData);
	UpdateFlame();
	m_light.Init();
	m_light.SetRange(LIGHT_RANGE);
	m_light.SetAffectPowParam(LIGHT_POW);
	UpdateLight();
	return true;
}

void Rocket::Update()
{
	if (m_isDead) {
		return;
	}
	if (m_player != nullptr && m_player->IsWorldPaused()) {
		m_light.Update();
		return;
	}
	float deltaTime = g_gameTime->GetFrameDeltaTime();
	m_time += deltaTime;
	float speed = min(START_SPEED + ACCELERATION * m_time, MAX_SPEED);
	float step = speed * deltaTime;
	Vector3 next = m_position + m_direction * step;

	Vector3 hitPos;
	bool isWallHit = PhysicsWorld::GetInstance()->RayTest(m_position, next, hitPos);
	if (isWallHit && m_player != nullptr && m_player->IsBodyPoint(hitPos)) {
		isWallHit = false;
	}
	Vector3 end = isWallHit ? hitPos : next;

	if (m_player != nullptr && m_player->HitTest(m_position, end, HIT_RADIUS)) {
		Explode(end, true);
		return;
	}
	if (isWallHit) {
		Explode(hitPos - m_direction * WALL_BACK, false);
		return;
	}

	m_position = next;
	m_traveled += step;
	if (m_traveled >= RANGE) {
		Explode(m_position, false);
		return;
	}

	m_smokeTimer -= deltaTime;
	EffectManager* effect = EffectManager::Get();
	while (m_smokeTimer <= 0.0f) {
		m_smokeTimer += SMOKE_INTERVAL;
		if (effect != nullptr) {
			effect->PlayRocketSmoke(m_position - m_direction * TAIL_OFFSET);
		}
	}

	Quaternion rotation;
	if (m_direction.Dot(Vector3::AxisZ) < OPPOSITE_DOT) {
		rotation.SetRotationDegY(180.0f);
	}
	else {
		rotation.SetRotation(Vector3::AxisZ, m_direction);
	}
	Quaternion spin;
	spin.SetRotationDeg(Vector3::AxisZ, SPIN_SPEED * m_time);
	spin.Multiply(rotation);
	m_model.SetPosition(m_position);
	m_model.SetRotation(spin);
	m_model.Update();
	UpdateFlame();
	UpdateLight();
}

void Rocket::UpdateFlame()
{
	Vector3 position = m_position - m_direction * FLAME_BACK;
	Vector3 toCamera = g_camera3D->GetPosition() - position;
	toCamera.Normalize();
	Quaternion face;
	if (toCamera.Dot(Vector3::AxisZ) < OPPOSITE_DOT) {
		face.SetRotationDegY(180.0f);
	}
	else {
		face.SetRotation(Vector3::AxisZ, toCamera);
	}
	Quaternion roll;
	roll.SetRotationDeg(Vector3::AxisZ, Random01() * 360.0f);
	roll.Multiply(face);
	float size = FLAME_SIZE * (1.0f - FLAME_FLICKER + Random01() * FLAME_FLICKER * 2.0f) / PLATE_SIZE;
	m_flameColor = { FLAME_COLOR.x, FLAME_COLOR.y, FLAME_COLOR.z, 1.0f };
	m_flame.SetPosition(position);
	m_flame.SetRotation(roll);
	m_flame.SetScale({ size, size, size });
	m_flame.Update();
}
void Rocket::UpdateLight()
{
	float flicker = 1.0f - LIGHT_FLICKER + Random01() * LIGHT_FLICKER;
	m_light.SetPosition(m_position - m_direction * TAIL_OFFSET);
	m_light.SetColor(LIGHT_COLOR * flicker);
	m_light.Update();
}

void Rocket::Explode(const Vector3& position, bool isDirectHit)
{
	m_isDead = true;
	EffectManager* effect = EffectManager::Get();
	if (effect != nullptr) {
		effect->PlayExplosion(position, EXPLOSION_SCALE);
	}
	SoundList::PlayAt(SoundId::GrenadeExplode, EXPLODE_VOLUME, position, EXPLODE_SOUND_RANGE);

	if (isDirectHit && m_player != nullptr) {
		m_player->Damage(m_damage);
	}
	else if (m_player != nullptr && !m_player->IsDead()) {
		Vector3 target = m_player->GetPosition();
		target.y += PLAYER_AIM_HEIGHT;
		float distance = (target - position).Length();
		if (distance < EXPLODE_RADIUS) {
			Vector3 toTarget = target - position;
			toTarget.Normalize();
			Vector3 start = position - m_direction * SIGHT_START_BACK;
			Vector3 sightEnd = target - toTarget * SIGHT_END_MARGIN;
			Vector3 hitPos;
			bool isBlocked = distance > SIGHT_END_MARGIN && PhysicsWorld::GetInstance()->RayTest(start, sightEnd, hitPos);
			if (!isBlocked) {
				float rate = 1.0f - distance / EXPLODE_RADIUS * (1.0f - EXPLODE_MIN_RATE);
				m_player->Damage(static_cast<int>(m_damage * rate));
			}
		}
	}
	m_light.SetColor(Vector3::Zero);
	m_light.Update();
	DeleteGO(this);
}

void Rocket::Render(RenderContext& rc)
{
	if (!m_isDead) {
		m_model.Draw(rc);
		m_flame.Draw(rc);
	}
}
