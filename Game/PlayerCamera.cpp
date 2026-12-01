#include "stdafx.h"
#include "PlayerCamera.h"
#include "Player.h"
#include "HitUtil.h"
#include "MathUtil.h"

namespace
{
	const float CAMERA_NEAR = 0.5f;
	const float CAMERA_FAR = 20000.0f;
	const float TPS_TARGET_HEIGHT = 50.0f;
	const float TPS_DISTANCE = 300.0f;
	const float TPS_HEIGHT = 50.0f;
	const float TPS_POP_START = 0.45f;
	const float TPS_LOOK_UP_MAX_DEGREE = 65.0f;
	const float TPS_LOOK_DOWN_MAX_DEGREE = 15.0f;
	const float TPS_LOOK_UP_PULL = 0.4f;
	const float TPS_LOOK_UP_CAMERA_HEIGHT = -25.0f;
	const float TPS_LOOK_DOWN_RAISE = 120.0f;
	const float LOOK_DISTANCE = 100.0f;
	const float ADS_ZOOM = 1.25f;
	const float SINK_EYE_HEIGHT = 15.0f;
	const float SINK_LOOK_DOWN = 0.35f;
	const float RISE_EYE_HEIGHT = 10.0f;
	const float SWITCH_SHAKE = 3.0f;
	const float SHAKE_FREQUENCY_X = 61.0f;
	const float SHAKE_FREQUENCY_Y = 47.0f;
	const float COLLISION_RADIUS = 15.0f;
	const float COLLISION_BUFFER = 10.0f;
	const float MIN_DISTANCE = 20.0f;
	const float DEATH_FALL_TIME = 0.75f;
	const float DEATH_EYE_HEIGHT = 28.0f;
	const float DEATH_ROLL = 72.0f;
	const float DEATH_LOOK_UP = 0.25f;
	const float DEATH_BOUNCE = 0.06f;
}

float PlayerCamera::GetDeathRate() const
{
	float rate = MathUtil::Clamp01(m_deathTimer / DEATH_FALL_TIME);
	float fall = rate * rate;
	if (rate >= 1.0f) {
		float after = m_deathTimer - DEATH_FALL_TIME;
		fall = 1.0f - DEATH_BOUNCE * expf(-after * 6.0f) * fabsf(sinf(after * 14.0f));
	}
	return fall;
}

PlayerCamera::~PlayerCamera()
{
	if (m_baseViewAngle > 0.0f) {
		g_camera3D->SetViewAngle(m_baseViewAngle);
	}
}

void PlayerCamera::Init()
{
	g_camera3D->SetNear(CAMERA_NEAR);
	g_camera3D->SetFar(CAMERA_FAR);
	m_baseViewAngle = g_camera3D->GetViewAngle();
	m_collider.Create(COLLISION_RADIUS);
	m_eyeHeight = Player::EYE_HEIGHT;
}

void PlayerCamera::Update(const Player& player)
{
	if (player.IsDead()) {
		m_deathTimer += g_gameTime->GetFrameDeltaTime();
	}
	Vector3 position;
	Vector3 target;
	float shake = 0.0f;
	bool isUnderView = player.IsUnderView();
	if (isUnderView) {
		CalcThirdPerson(player, position, target, shake);
	}
	else {
		CalcFirstPerson(player, position, target, shake);
	}
	ApplyShake(player, shake, position, target);

	g_camera3D->SetPosition(position);
	g_camera3D->SetTarget(target);
	Vector3 up = Vector3::Up;
	float roll = -Player::LEAN_ROLL * player.GetLean();
	if (m_deathTimer > 0.0f) {
		roll += DEATH_ROLL * GetDeathRate();
	}
	if (fabsf(roll) > 0.001f && !isUnderView) {
		Quaternion rollRotation;
		rollRotation.SetRotation(player.GetForward(), Math::DegToRad(roll));
		rollRotation.Apply(up);
	}
	g_camera3D->SetUp(up);
	g_camera3D->SetViewAngle(m_baseViewAngle / (1.0f + (ADS_ZOOM - 1.0f) * player.GetAimRate()));
}

void PlayerCamera::CalcThirdPerson(const Player& player, Vector3& position, Vector3& target, float& shake) const
{
	float progress = player.GetSwitchProgress();
	Vector3 pivot = player.GetPosition();
	pivot.y += TPS_TARGET_HEIGHT;
	float pitch = player.GetDivePitch();
	float lookUp = MathUtil::Clamp01(pitch / TPS_LOOK_UP_MAX_DEGREE);
	float lookDown = MathUtil::Clamp01(-pitch / TPS_LOOK_DOWN_MAX_DEGREE);
	float distance = TPS_DISTANCE * (1.0f - TPS_LOOK_UP_PULL * lookUp);
	float height = TPS_HEIGHT * (1.0f - lookUp) + TPS_LOOK_UP_CAMERA_HEIGHT * lookUp + TPS_LOOK_DOWN_RAISE * lookDown;
	Vector3 desired = pivot - player.GetForward() * distance + Vector3::Up * height;
	target = pivot + Vector3::Up * (tanf(Math::DegToRad(pitch)) * distance);
	if (player.IsDiving() && player.IsSwitching()) {
		float rate = (progress - Player::SWITCH_CUT) / (1.0f - Player::SWITCH_CUT);
		float pull = TPS_POP_START + (1.0f - TPS_POP_START) * (1.0f - (1.0f - rate) * (1.0f - rate));
		desired = pivot + (desired - pivot) * pull;
		shake = SWITCH_SHAKE * (1.0f - rate);
	}
	else if (!player.IsDiving()) {
		shake = SWITCH_SHAKE * progress / Player::SWITCH_CUT;
	}
	position = ResolveCollision(pivot, desired);
}

void PlayerCamera::CalcFirstPerson(const Player& player, Vector3& position, Vector3& target, float& shake)
{
	float progress = player.GetSwitchProgress();
	Vector3 lookDir = player.GetLookDirection();
	float eyeHeight = Player::EYE_HEIGHT;
	if (player.IsDiving()) {
		float rate = progress / Player::SWITCH_CUT;
		eyeHeight = Player::EYE_HEIGHT + (SINK_EYE_HEIGHT - Player::EYE_HEIGHT) * rate * rate;
		lookDir.y -= SINK_LOOK_DOWN * rate;
		shake = SWITCH_SHAKE * rate;
	}
	else if (player.IsSwitching()) {
		float rate = (progress - Player::SWITCH_CUT) / (1.0f - Player::SWITCH_CUT);
		eyeHeight = RISE_EYE_HEIGHT + (Player::EYE_HEIGHT - RISE_EYE_HEIGHT) * MathUtil::EaseOutBack(rate);
		shake = SWITCH_SHAKE * (1.0f - rate);
	}
	if (m_deathTimer > 0.0f) {
		float deathRate = GetDeathRate();
		eyeHeight += (DEATH_EYE_HEIGHT - eyeHeight) * deathRate;
		lookDir.y += DEATH_LOOK_UP * deathRate;
	}
	m_eyeHeight = eyeHeight;
	position = player.GetPosition();
	position.y += eyeHeight;
	position += player.GetLeanOffset();
	target = position + lookDir * LOOK_DISTANCE;
}

void PlayerCamera::ApplyShake(const Player& player, float shake, Vector3& position, Vector3& target)
{
	if (shake <= 0.0f) {
		return;
	}
	m_shakeTime += g_gameTime->GetFrameDeltaTime();
	Vector3 right = Cross(Vector3::Up, player.GetForward());
	Vector3 offset = right * sinf(m_shakeTime * SHAKE_FREQUENCY_X) + Vector3::Up * sinf(m_shakeTime * SHAKE_FREQUENCY_Y + 1.3f);
	position += offset * shake;
	target += offset * shake * 0.5f;
}

Vector3 PlayerCamera::ResolveCollision(const Vector3& target, const Vector3& desired) const
{
	Vector3 toCamera = desired - target;
	float distance = toCamera.Length();
	if (distance < 0.01f) {
		return desired;
	}

	btTransform start;
	start.setIdentity();
	start.setOrigin(btVector3(target.x, target.y, target.z));
	btTransform end;
	end.setIdentity();
	end.setOrigin(btVector3(desired.x, desired.y, desired.z));
	HitUtil::StaticSweepResult result;
	PhysicsWorld::GetInstance()->ConvexSweepTest(static_cast<const btConvexShape*>(m_collider.GetBody()), start, end, result);
	if (!result.isHit) {
		return desired;
	}

	toCamera.Normalize();
	float safeDistance = distance * result.hitFraction - COLLISION_BUFFER;
	if (safeDistance < MIN_DISTANCE) {
		safeDistance = MIN_DISTANCE;
	}
	return target + toCamera * safeDistance;
}
