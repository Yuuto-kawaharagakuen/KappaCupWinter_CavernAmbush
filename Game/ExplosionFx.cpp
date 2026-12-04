#include "stdafx.h"
#include "ExplosionFx.h"
#include "MathUtil.h"

namespace
{
	const char* const FIREBALL_MODEL_PATH = "Assets/modelData/FxFireball.tkm";
	const char* const SMOKE_MODEL_PATH = "Assets/modelData/FxSmoke.tkm";
	const char* const GLOW_SHADER_PATH = "Assets/shader/FxGlow.fx";
	const char* const TRANS_SHADER_PATH = "Assets/shader/SandDust.fx";
	const float PLATE_SIZE = 20.0f;
	const float HIDDEN_Y = -100000.0f;
	const float OPPOSITE_DOT = -0.999f;

	const Vector3 FLASH_COLOR = { 1.0f, 0.95f, 0.82f };
	const float FLASH_LIFE = 0.08f;
	const float FLASH_GROW_TIME = 0.05f;
	const float FLASH_SIZE_START = 150.0f;
	const float FLASH_SIZE_END = 400.0f;
	const float FLASH_TOWARD_CAMERA = 30.0f;

	const Vector3 FIRE_COLORS[] = {
		{ 1.0f, 0.92f, 0.74f },
		{ 1.0f, 0.58f, 0.2f },
		{ 0.55f, 0.2f, 0.07f },
		{ 0.14f, 0.1f, 0.08f },
	};
	const float FIRE_COLOR_KEYS[] = { 0.0f, 0.15f, 0.5f, 1.0f };
	const float FIRE_GROW_TIME = 0.05f;
	const float FIRE_FADE_START = 0.4f;
	const float FIRE_LATE_GROWTH = 0.2f;
	const float FIRE_CENTER_HEIGHT = 110.0f;
	const float FIRE_CENTER_SIZE = 280.0f;
	const int FIRE_SIDE_COUNT = 7;
	const float FIRE_SIDE_OFFSET_MIN = 70.0f;
	const float FIRE_SIDE_OFFSET_MAX = 120.0f;
	const float FIRE_SIDE_SIZE_MIN = 150.0f;
	const float FIRE_SIDE_SIZE_MAX = 210.0f;
	const float FIRE_SIDE_SPEED = 170.0f;
	const float FIRE_LIFE_MIN = 0.2f;
	const float FIRE_LIFE_MAX = 0.32f;

	const float PLATE_VISIBLE_RATE = 0.4f;
	const float TOWARD_CAMERA_RATE = 0.3f;
	const float TOWARD_CAMERA_MAX_RATE = 0.5f;
	const float CEILING_RAY_LENGTH = 1500.0f;

	const Vector3 SMOKE_WARM_COLOR = { 0.7f, 0.42f, 0.22f };
	const Vector3 DUST_COLOR = { 0.6f, 0.51f, 0.39f };
	const Vector3 SOOT_COLOR = { 0.24f, 0.22f, 0.2f };
	const float SMOKE_WARM_TIME = 0.15f;
	const float SMOKE_FADE_IN = 0.06f;
	const float SMOKE_HOLD = 0.6f;
	const float SMOKE_ALPHA = 0.8f;
	const int RING_COUNT = 12;
	const float RING_SPEED = 1100.0f;
	const float RING_DRAG = 4.5f;
	const float RING_HEIGHT = 50.0f;
	const int COLUMN_COUNT = 8;
	const float COLUMN_SPEED_MIN = 700.0f;
	const float COLUMN_SPEED_MAX = 1000.0f;
	const float COLUMN_DRAG = 2.5f;
	const int CORE_COUNT = 4;
	const int JET_COUNT = 6;
	const float JET_SPEED_MIN = 1400.0f;
	const float JET_SPEED_MAX = 1900.0f;
	const float JET_SPREAD = 0.35f;
	const float JET_DRAG = 3.5f;


	const Vector3 LIGHT_COLOR = { 5.0f, 3.2f, 1.4f };
	const float LIGHT_RANGE = 650.0f;
	const float LIGHT_POW = 1.4f;
	const float LIGHT_TIME = 0.3f;
	const float LIGHT_HEIGHT = 80.0f;

	float RandomRange(float minValue, float maxValue)
	{
		return minValue + (maxValue - minValue) * (static_cast<float>(rand()) / RAND_MAX);
	}

	Vector3 RandomSide()
	{
		float angle = RandomRange(0.0f, Math::PI2);
		return { sinf(angle), 0.0f, cosf(angle) };
	}

	float EaseOutCubic(float t)
	{
		float inv = 1.0f - MathUtil::Clamp01(t);
		return 1.0f - inv * inv * inv;
	}

	Vector3 LerpColor(const Vector3& a, const Vector3& b, float t)
	{
		return a + (b - a) * MathUtil::Clamp01(t);
	}

	Vector3 FireColor(float rate)
	{
		for (int i = 1; i < 4; i++) {
			if (rate <= FIRE_COLOR_KEYS[i]) {
				float t = (rate - FIRE_COLOR_KEYS[i - 1]) / (FIRE_COLOR_KEYS[i] - FIRE_COLOR_KEYS[i - 1]);
				return LerpColor(FIRE_COLORS[i - 1], FIRE_COLORS[i], t);
			}
		}
		return FIRE_COLORS[3];
	}

	void Hide(ForwardModel& model)
	{
		model.SetPosition({ 0.0f, HIDDEN_Y, 0.0f });
		model.Update();
	}
}

void ExplosionFx::InitPlate(Plate& plate, const char* tkmPath, const char* fxPath, bool isAdditive)
{
	ModelInitData initData;
	initData.m_tkmFilePath = tkmPath;
	initData.m_fxFilePath = fxPath;
	initData.m_vsEntryPointFunc = "VSMain";
	initData.m_psEntryPointFunc = "PSMain";
	initData.m_expandConstantBuffer = &plate.color;
	initData.m_expandConstantBufferSize = sizeof(plate.color);
	initData.m_alphaBlendMode = isAdditive ? AlphaBlendMode_Add : AlphaBlendMode_Trans;
	initData.m_isDepthWrite = false;
	initData.m_cullMode = D3D12_CULL_MODE_NONE;
	plate.model.Init(initData);
	Hide(plate.model);
}

void ExplosionFx::Init()
{
	for (auto& plate : m_flashes) {
		InitPlate(plate, FIREBALL_MODEL_PATH, GLOW_SHADER_PATH, true);
	}
	for (auto& plate : m_fires) {
		InitPlate(plate, FIREBALL_MODEL_PATH, TRANS_SHADER_PATH, false);
	}
	for (auto& plate : m_smokes) {
		InitPlate(plate, SMOKE_MODEL_PATH, TRANS_SHADER_PATH, false);
	}
	m_light.Init();
	m_light.SetColor(Vector3::Zero);
	m_light.SetRange(LIGHT_RANGE);
	m_light.SetAffectPowParam(LIGHT_POW);
	m_light.SetPosition({ 0.0f, HIDDEN_Y, 0.0f });
	m_light.Update();
}

ExplosionFx::Plate& ExplosionFx::NextPlate(Plate* plates, int count, int& next)
{
	Plate& plate = plates[next];
	next = (next + 1) % count;
	return plate;
}

void ExplosionFx::SpawnPlate(Plate& plate, EnKind kind, const Vector3& position, const Vector3& velocity, float sizeStart, float sizeEnd, float drag, float delay, float life, float alpha)
{
	plate.kind = kind;
	plate.position = position;
	plate.baseY = position.y;
	plate.groundY = m_spawnGroundY;
	plate.ceilingY = m_spawnCeilingY;
	plate.tint = m_spawnTint;
	plate.velocity = velocity;
	plate.sizeStart = sizeStart / PLATE_SIZE;
	plate.sizeEnd = sizeEnd / PLATE_SIZE;
	plate.drag = drag;
	plate.delay = delay;
	plate.time = 0.0f;
	plate.life = life;
	plate.alpha = alpha;
	plate.roll = RandomRange(0.0f, 360.0f);
	plate.rollSpeed = RandomRange(-40.0f, 40.0f);
	plate.color.w = 0.0f;
	plate.isActive = true;
	Hide(plate.model);
}

void ExplosionFx::Play(const Vector3& position, float groundY, float scale)
{
	m_spawnGroundY = groundY;
	m_spawnCeilingY = groundY + CEILING_RAY_LENGTH;
	Vector3 rayStart = position;
	rayStart.y = max(position.y, groundY + 20.0f);
	Vector3 rayEnd = rayStart;
	rayEnd.y = groundY + CEILING_RAY_LENGTH;
	Vector3 hitPosition;
	if (PhysicsWorld::GetInstance()->RayTest(rayStart, rayEnd, hitPosition)) {
		m_spawnCeilingY = hitPosition.y;
	}

	Vector3 toCamera = g_camera3D->GetPosition() - position;
	toCamera.Normalize();
	SpawnPlate(NextPlate(m_flashes, FLASH_COUNT, m_nextFlash), enKind_Flash, position + toCamera * FLASH_TOWARD_CAMERA, Vector3::Zero, FLASH_SIZE_START * scale, FLASH_SIZE_END * scale, 0.0f, 0.0f, FLASH_LIFE, 1.0f);

	Vector3 fireCenter = position;
	fireCenter.y = max(position.y, groundY + FIRE_CENTER_HEIGHT * scale);
	float centerSize = FIRE_CENTER_SIZE * scale;
	SpawnPlate(NextPlate(m_fires, FIRE_COUNT, m_nextFire), enKind_Fire, fireCenter, Vector3::Up * 40.0f, centerSize * 0.4f, centerSize, 0.0f, 0.0f, RandomRange(FIRE_LIFE_MIN, FIRE_LIFE_MAX), 1.0f);
	for (int i = 0; i < FIRE_SIDE_COUNT; i++) {
		float angle = Math::PI2 * (i + RandomRange(-0.3f, 0.3f)) / FIRE_SIDE_COUNT;
		Vector3 side = { sinf(angle), 0.0f, cosf(angle) };
		Vector3 offset = side * (RandomRange(FIRE_SIDE_OFFSET_MIN, FIRE_SIDE_OFFSET_MAX) * scale);
		offset.y = RandomRange(-40.0f, 140.0f) * scale;
		Vector3 velocity = side * (FIRE_SIDE_SPEED * scale);
		velocity.y = RandomRange(60.0f, 200.0f) * scale;
		float size = RandomRange(FIRE_SIDE_SIZE_MIN, FIRE_SIDE_SIZE_MAX) * scale;
		SpawnPlate(NextPlate(m_fires, FIRE_COUNT, m_nextFire), enKind_Fire, fireCenter + offset, velocity, size * 0.35f, size, 3.0f, RandomRange(0.0f, 0.04f), RandomRange(FIRE_LIFE_MIN, FIRE_LIFE_MAX), 1.0f);
	}

	Vector3 ground = position;
	ground.y = groundY;
	m_spawnTint = DUST_COLOR;
	for (int i = 0; i < JET_COUNT; i++) {
		Vector3 velocity = RandomSide() * RandomRange(0.0f, JET_SPREAD);
		velocity.y = 1.0f;
		velocity.Normalize();
		velocity *= RandomRange(JET_SPEED_MIN, JET_SPEED_MAX) * scale;
		Vector3 start = ground;
		start.y += 30.0f * scale;
		SpawnPlate(NextPlate(m_smokes, SMOKE_COUNT, m_nextSmoke), enKind_Smoke, start, velocity, 50.0f * scale, RandomRange(150.0f, 200.0f) * scale, JET_DRAG, 0.0f, RandomRange(1.3f, 1.8f), SMOKE_ALPHA);
	}
	for (int i = 0; i < RING_COUNT; i++) {
		float angle = Math::PI2 * (i + RandomRange(-0.3f, 0.3f)) / RING_COUNT;
		Vector3 side = { sinf(angle), 0.0f, cosf(angle) };
		Vector3 start = ground + side * (20.0f * scale);
		start.y += RING_HEIGHT * scale;
		Vector3 velocity = side * (RING_SPEED * RandomRange(0.9f, 1.05f) * scale);
		velocity.y = 15.0f;
		SpawnPlate(NextPlate(m_smokes, SMOKE_COUNT, m_nextSmoke), enKind_Smoke, start, velocity, 90.0f * scale, RandomRange(190.0f, 230.0f) * scale, RING_DRAG, RandomRange(0.0f, 0.04f), RandomRange(2.5f, 3.2f), SMOKE_ALPHA);
	}
	m_spawnTint = SOOT_COLOR;
	for (int i = 0; i < COLUMN_COUNT; i++) {
		Vector3 side = RandomSide();
		Vector3 start = ground + side * (RandomRange(0.0f, 30.0f) * scale);
		start.y += 80.0f * scale;
		Vector3 velocity = side * (RandomRange(40.0f, 100.0f) * scale);
		velocity.y = RandomRange(COLUMN_SPEED_MIN, COLUMN_SPEED_MAX) * scale;
		SpawnPlate(NextPlate(m_smokes, SMOKE_COUNT, m_nextSmoke), enKind_Smoke, start, velocity, 120.0f * scale, RandomRange(280.0f, 340.0f) * scale, COLUMN_DRAG, RandomRange(0.08f, 0.16f), RandomRange(3.5f, 4.5f), SMOKE_ALPHA);
	}
	for (int i = 0; i < CORE_COUNT; i++) {
		Vector3 velocity = RandomSide() * (60.0f * scale);
		velocity.y = 80.0f * scale;
		SpawnPlate(NextPlate(m_smokes, SMOKE_COUNT, m_nextSmoke), enKind_Smoke, fireCenter, velocity, 180.0f * scale, 320.0f * scale, 1.5f, RandomRange(0.15f, 0.25f), RandomRange(3.0f, 3.8f), SMOKE_ALPHA);
	}
	m_spawnTint = Vector3::One;


	m_lightPosition = ground;
	m_lightPosition.y += LIGHT_HEIGHT * scale;
	m_lightTime = 0.0f;
	m_lightScale = scale;
}

void ExplosionFx::Update(float deltaTime)
{
	for (auto& plate : m_smokes) {
		UpdatePlate(plate, deltaTime);
	}
	for (auto& plate : m_fires) {
		UpdatePlate(plate, deltaTime);
	}
	for (auto& plate : m_flashes) {
		UpdatePlate(plate, deltaTime);
	}
	UpdateLight(deltaTime);
}

void ExplosionFx::UpdatePlate(Plate& plate, float deltaTime)
{
	if (!plate.isActive) {
		return;
	}
	if (plate.delay > 0.0f) {
		plate.delay -= deltaTime;
		return;
	}
	plate.time += deltaTime;
	float rate = plate.time / plate.life;
	if (rate >= 1.0f) {
		plate.isActive = false;
		Hide(plate.model);
		return;
	}
	float drag = max(0.0f, 1.0f - plate.drag * deltaTime);
	plate.velocity *= drag;
	plate.position += plate.velocity * deltaTime;
	plate.roll += plate.rollSpeed * deltaTime;

	float size = plate.sizeEnd;
	Vector3 color = FLASH_COLOR;
	float alpha = plate.alpha;
	switch (plate.kind) {
	case enKind_Flash: {
		float grow = EaseOutCubic(plate.time / FLASH_GROW_TIME);
		size = plate.sizeStart + (plate.sizeEnd - plate.sizeStart) * grow;
		alpha = plate.time < FLASH_GROW_TIME ? 1.0f : 1.0f - (plate.time - FLASH_GROW_TIME) / (plate.life - FLASH_GROW_TIME);
		break;
	}
	case enKind_Fire: {
		float grow = EaseOutCubic(plate.time / FIRE_GROW_TIME);
		size = (plate.sizeStart + (plate.sizeEnd - plate.sizeStart) * grow) * (1.0f + FIRE_LATE_GROWTH * rate);
		color = FireColor(rate);
		alpha = rate < FIRE_FADE_START ? 1.0f : 1.0f - (rate - FIRE_FADE_START) / (1.0f - FIRE_FADE_START);
		break;
	}
	case enKind_Smoke: {
		size = plate.sizeStart + (plate.sizeEnd - plate.sizeStart) * sqrtf(rate);
		color = LerpColor(SMOKE_WARM_COLOR, plate.tint, plate.time / SMOKE_WARM_TIME);
		float fadeIn = MathUtil::Clamp01(plate.time / SMOKE_FADE_IN);
		float fadeOut = plate.time < SMOKE_HOLD ? 1.0f : 1.0f - (plate.time - SMOKE_HOLD) / (plate.life - SMOKE_HOLD);
		alpha = plate.alpha * fadeIn * fadeOut;
		break;
	}
	}
	plate.color = { color.x, color.y, color.z, MathUtil::Clamp01(alpha) };

	float visibleRadius = size * PLATE_SIZE * PLATE_VISIBLE_RATE;
	float minY = plate.groundY + visibleRadius;
	float maxY = plate.ceilingY - visibleRadius;
	Vector3 drawPosition = plate.position;
	if (minY > maxY) {
		drawPosition.y = (plate.groundY + plate.ceilingY) * 0.5f;
	}
	else {
		drawPosition.y = min(max(drawPosition.y, minY), maxY);
	}
	Vector3 toCamera = g_camera3D->GetPosition() - drawPosition;
	float cameraDistance = toCamera.Length();
	toCamera.Normalize();
	drawPosition += toCamera * min(size * PLATE_SIZE * TOWARD_CAMERA_RATE, cameraDistance * TOWARD_CAMERA_MAX_RATE);
	Quaternion face;
	if (toCamera.Dot(Vector3::AxisZ) < OPPOSITE_DOT) {
		face.SetRotationDegY(180.0f);
	}
	else {
		face.SetRotation(Vector3::AxisZ, toCamera);
	}
	Quaternion rotation;
	rotation.SetRotationDeg(Vector3::AxisZ, plate.roll);
	rotation.Multiply(face);
	plate.model.SetPosition(drawPosition);
	plate.model.SetRotation(rotation);
	plate.model.SetScale({ size, size, size });
	plate.model.Update();
}

void ExplosionFx::UpdateLight(float deltaTime)
{
	if (m_lightTime < 0.0f) {
		m_light.Update();
		return;
	}
	m_lightTime += deltaTime;
	float rate = MathUtil::Clamp01(m_lightTime / LIGHT_TIME);
	float fade = (1.0f - rate) * (1.0f - rate);
	m_light.SetPosition(m_lightPosition);
	m_light.SetColor(LIGHT_COLOR * (fade * m_lightScale));
	m_light.Update();
	if (rate >= 1.0f) {
		m_lightTime = -1.0f;
		m_light.SetColor(Vector3::Zero);
		m_light.Update();
	}
}

void ExplosionFx::Draw(RenderContext& rc)
{
	for (auto& plate : m_smokes) {
		if (plate.isActive && plate.delay <= 0.0f) {
			plate.model.Draw(rc);
		}
	}
	for (auto& plate : m_fires) {
		if (plate.isActive && plate.delay <= 0.0f) {
			plate.model.Draw(rc);
		}
	}
	for (auto& plate : m_flashes) {
		if (plate.isActive && plate.delay <= 0.0f) {
			plate.model.Draw(rc);
		}
	}
}
