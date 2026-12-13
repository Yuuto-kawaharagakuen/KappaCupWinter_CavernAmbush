#include "stdafx.h"
#include "Campfire.h"

namespace
{
	const char* const LOGS_PATH = "Assets/modelData/CampfireLogs.tkm";
	const char* const EMBERS_PATH = "Assets/modelData/CampfireEmbers.tkm";
	const char* const PLATE_PATH = "Assets/modelData/SandDust.tkm";
	const char* const SMOKE_PATH = "Assets/modelData/FxSmoke.tkm";
	const char* const EMISSIVE_SHADER_PATH = "Assets/shader/Emissive.fx";
	const char* const FLAME_SHADER_PATH = "Assets/shader/CampfireFlame.fx";
	const char* const GLOW_SHADER_PATH = "Assets/shader/FxGlow.fx";
	const char* const SMOKE_SHADER_PATH = "Assets/shader/SandDust.fx";
	const float PLATE_SIZE = 20.0f;
	const float OPPOSITE_DOT = -0.999f;

	struct FlameLayout
	{
		float side;
		float front;
		float width;
		float height;
		float emission;
	};
	const FlameLayout FLAME_LAYOUTS[] = {
		{ 0.0f, 0.0f, 92.0f, 145.0f, 0.85f },
		{ -17.0f, 7.0f, 62.0f, 95.0f, 0.6f },
		{ 18.0f, 10.0f, 58.0f, 84.0f, 0.6f },
	};
	const float FLAME_BASE_Y = 2.0f;

	const float EMBER_EMISSION = 1.25f;
	const float EMBER_FLICKER = 0.2f;

	const Vector3 SPARK_COLOR = { 1.0f, 0.5f, 0.12f };
	const float SPARK_RADIUS = 20.0f;
	const float SPARK_START_Y = 25.0f;
	const float SPARK_SPEED_MIN = 60.0f;
	const float SPARK_SPEED_MAX = 130.0f;
	const float SPARK_SIDE_SPEED = 18.0f;
	const float SPARK_SWAY = 22.0f;
	const float SPARK_LIFE_MIN = 0.8f;
	const float SPARK_LIFE_MAX = 2.0f;
	const float SPARK_SIZE_MIN = 1.6f;
	const float SPARK_SIZE_MAX = 3.0f;

	const Vector3 SMOKE_COLOR = { 0.2f, 0.19f, 0.18f };
	const float SMOKE_ALPHA = 0.16f;
	const float SMOKE_START_Y = 85.0f;
	const float SMOKE_SPEED = 42.0f;
	const float SMOKE_SIDE_SPEED = 7.0f;
	const float SMOKE_LIFE = 3.5f;
	const float SMOKE_SIZE_START = 35.0f;
	const float SMOKE_SIZE_END = 110.0f;

	const float LIGHT_HEIGHT = 70.0f;
	const Vector3 LIGHT_COLOR = { 3.2f, 2.0f, 1.0f };
	const float LIGHT_RANGE = 380.0f;
	const float LIGHT_POW = 2.0f;
	const float LIGHT_FLICKER = 0.12f;

	float Random01()
	{
		return static_cast<float>(rand()) / RAND_MAX;
	}

	float RandomRange(float minValue, float maxValue)
	{
		return minValue + (maxValue - minValue) * Random01();
	}

	float CalcFlicker(float time)
	{
		return (sinf(time * 13.0f) + sinf(time * 7.3f + 1.0f) * 0.7f + sinf(time * 21.0f + 2.0f) * 0.4f) / 2.1f;
	}

	Quaternion CalcFaceRotation(const Vector3& position, float roll)
	{
		Vector3 toCamera = g_camera3D->GetPosition() - position;
		toCamera.Normalize();
		Quaternion face;
		if (toCamera.Dot(Vector3::AxisZ) < OPPOSITE_DOT) {
			face.SetRotationDegY(180.0f);
		}
		else {
			face.SetRotation(Vector3::AxisZ, toCamera);
		}
		Quaternion rotation;
		rotation.SetRotationDeg(Vector3::AxisZ, roll);
		rotation.Multiply(face);
		return rotation;
	}

	void InitPlate(ForwardModel& model, const char* modelPath, const char* shaderPath, void* param, int paramSize, AlphaBlendMode blendMode)
	{
		ModelInitData initData;
		initData.m_tkmFilePath = modelPath;
		initData.m_fxFilePath = shaderPath;
		initData.m_vsEntryPointFunc = "VSMain";
		initData.m_psEntryPointFunc = "PSMain";
		initData.m_expandConstantBuffer = param;
		initData.m_expandConstantBufferSize = paramSize;
		initData.m_alphaBlendMode = blendMode;
		initData.m_isDepthWrite = false;
		initData.m_cullMode = D3D12_CULL_MODE_NONE;
		model.Init(initData);
	}
}

void Campfire::Init(const Vector3& position, float phase)
{
	m_position = position;
	m_time = phase;

	m_logs.Init(LOGS_PATH);
	m_logs.SetPosition(position);
	m_logs.Update();

	ModelInitData emberData;
	emberData.m_tkmFilePath = EMBERS_PATH;
	emberData.m_fxFilePath = EMISSIVE_SHADER_PATH;
	emberData.m_vsEntryPointFunc = "VSMain";
	emberData.m_psEntryPointFunc = "PSMain";
	emberData.m_expandConstantBuffer = &m_emberEmission;
	emberData.m_expandConstantBufferSize = sizeof(m_emberEmission);
	m_embers.Init(emberData);
	m_embers.SetPosition(position);
	m_embers.Update();

	for (int i = 0; i < FLAME_NUM; i++) {
		Flame& flame = m_flames[i];
		flame.param.seed = phase + static_cast<float>(i) * 3.7f + 1.0f;
		flame.param.emission = FLAME_LAYOUTS[i].emission;
		InitPlate(flame.model, PLATE_PATH, FLAME_SHADER_PATH, &flame.param, sizeof(flame.param), AlphaBlendMode_Add);
	}
	for (Particle& spark : m_sparks) {
		InitPlate(spark.model, PLATE_PATH, GLOW_SHADER_PATH, &spark.color, sizeof(spark.color), AlphaBlendMode_Add);
		SpawnSpark(spark);
		spark.time = spark.life * Random01();
		spark.position += spark.velocity * spark.time;
	}
	for (int i = 0; i < SMOKE_NUM; i++) {
		Particle& smoke = m_smokes[i];
		InitPlate(smoke.model, SMOKE_PATH, SMOKE_SHADER_PATH, &smoke.color, sizeof(smoke.color), AlphaBlendMode_Trans);
		SpawnSmoke(smoke);
		smoke.time = smoke.life * static_cast<float>(i) / SMOKE_NUM;
		smoke.position += smoke.velocity * smoke.time;
	}

	m_light.Init();
	Vector3 lightPosition = position;
	lightPosition.y += LIGHT_HEIGHT;
	m_light.SetPosition(lightPosition);
	m_light.SetRange(LIGHT_RANGE);
	m_light.SetAffectPowParam(LIGHT_POW);
	Update(0.0f);
}

void Campfire::SpawnSpark(Particle& spark)
{
	float angle = Random01() * Math::PI * 2.0f;
	float radius = SPARK_RADIUS * Random01();
	spark.position = m_position;
	spark.position.x += cosf(angle) * radius;
	spark.position.y += SPARK_START_Y;
	spark.position.z += sinf(angle) * radius;
	spark.velocity = {
		RandomRange(-SPARK_SIDE_SPEED, SPARK_SIDE_SPEED),
		RandomRange(SPARK_SPEED_MIN, SPARK_SPEED_MAX),
		RandomRange(-SPARK_SIDE_SPEED, SPARK_SIDE_SPEED),
	};
	spark.time = 0.0f;
	spark.life = RandomRange(SPARK_LIFE_MIN, SPARK_LIFE_MAX);
	spark.size = RandomRange(SPARK_SIZE_MIN, SPARK_SIZE_MAX);
	spark.roll = Random01() * 360.0f;
}

void Campfire::SpawnSmoke(Particle& smoke)
{
	smoke.position = m_position;
	smoke.position.y += SMOKE_START_Y;
	smoke.velocity = {
		RandomRange(-SMOKE_SIDE_SPEED, SMOKE_SIDE_SPEED),
		SMOKE_SPEED,
		RandomRange(-SMOKE_SIDE_SPEED, SMOKE_SIDE_SPEED),
	};
	smoke.time = 0.0f;
	smoke.life = SMOKE_LIFE;
	smoke.roll = Random01() * 360.0f;
}

void Campfire::Update(float deltaTime)
{
	m_time += deltaTime;
	float flicker = CalcFlicker(m_time);
	m_emberEmission = EMBER_EMISSION * (1.0f + EMBER_FLICKER * sinf(m_time * 2.3f));
	UpdateFlames();
	UpdateSparks(deltaTime);
	UpdateSmokes(deltaTime);
	m_light.SetColor(LIGHT_COLOR * (1.0f + LIGHT_FLICKER * flicker));
	m_light.Update();
}

void Campfire::UpdateFlames()
{
	Vector3 toCamera = g_camera3D->GetPosition() - m_position;
	toCamera.y = 0.0f;
	if (toCamera.LengthSq() < 1.0f) {
		toCamera = Vector3::AxisZ;
	}
	toCamera.Normalize();
	Vector3 right = { toCamera.z, 0.0f, -toCamera.x };
	Quaternion rotation;
	rotation.SetRotation(Vector3::AxisY, atan2f(toCamera.x, toCamera.z));
	for (int i = 0; i < FLAME_NUM; i++) {
		const FlameLayout& layout = FLAME_LAYOUTS[i];
		Flame& flame = m_flames[i];
		flame.param.time = m_time;
		Vector3 position = m_position + right * layout.side + toCamera * layout.front;
		position.y += FLAME_BASE_Y + layout.height * 0.5f;
		flame.model.SetPosition(position);
		flame.model.SetRotation(rotation);
		flame.model.SetScale({ layout.width / PLATE_SIZE, layout.height / PLATE_SIZE, 1.0f });
		flame.model.Update();
	}
}

void Campfire::UpdateSparks(float deltaTime)
{
	for (Particle& spark : m_sparks) {
		spark.time += deltaTime;
		if (spark.time >= spark.life) {
			SpawnSpark(spark);
		}
		spark.position += spark.velocity * deltaTime;
		spark.position.x += sinf(m_time * 4.0f + spark.roll) * SPARK_SWAY * deltaTime;
		spark.position.z += cosf(m_time * 3.3f + spark.roll) * SPARK_SWAY * deltaTime;
		float rate = spark.time / spark.life;
		float size = spark.size * (1.0f - rate * 0.5f) / PLATE_SIZE;
		spark.color = { SPARK_COLOR.x * 3.0f, SPARK_COLOR.y * 3.0f, SPARK_COLOR.z * 3.0f, 1.0f - rate * rate };
		spark.model.SetPosition(spark.position);
		spark.model.SetRotation(CalcFaceRotation(spark.position, 0.0f));
		spark.model.SetScale({ size, size, size });
		spark.model.Update();
	}
}

void Campfire::UpdateSmokes(float deltaTime)
{
	for (Particle& smoke : m_smokes) {
		smoke.time += deltaTime;
		if (smoke.time >= smoke.life) {
			SpawnSmoke(smoke);
		}
		smoke.position += smoke.velocity * deltaTime;
		float rate = smoke.time / smoke.life;
		float size = (SMOKE_SIZE_START + (SMOKE_SIZE_END - SMOKE_SIZE_START) * rate) / PLATE_SIZE;
		smoke.color = { SMOKE_COLOR.x, SMOKE_COLOR.y, SMOKE_COLOR.z, SMOKE_ALPHA * sinf(rate * Math::PI) };
		smoke.model.SetPosition(smoke.position);
		smoke.model.SetRotation(CalcFaceRotation(smoke.position, smoke.roll + rate * 40.0f));
		smoke.model.SetScale({ size, size, size });
		smoke.model.Update();
	}
}

void Campfire::Draw(RenderContext& rc)
{
	m_logs.Draw(rc);
	m_embers.Draw(rc);
	for (Particle& smoke : m_smokes) {
		smoke.model.Draw(rc);
	}
	for (Flame& flame : m_flames) {
		flame.model.Draw(rc);
	}
	for (Particle& spark : m_sparks) {
		spark.model.Draw(rc);
	}
}