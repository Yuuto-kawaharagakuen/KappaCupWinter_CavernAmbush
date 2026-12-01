#include "stdafx.h"
#include "Stage.h"

namespace
{
	const Vector3 CAVE_AMBIENT = { 0.11f, 0.115f, 0.13f };
	const int SUN_LIGHT_NO = 0;
	const int OUTDOOR_PARAM_LIGHT_NO = 3;
	const Vector3 OUTDOOR_SUN_DIRECTION = { -0.6f, -0.75f, -0.3f };
	const Vector3 OUTDOOR_SUN_COLOR = { 2.4f, 2.15f, 1.8f };
	const Vector3 OUTDOOR_AMBIENT = { 0.55f, 0.53f, 0.5f };
	const float OUTDOOR_BLEND_LENGTH = 1400.0f;
	const Vector3 DAYLIGHT_COLOR = { 5.5f, 5.0f, 4.2f };
	const float DAYLIGHT_RANGE = 1700.0f;
	const float DAYLIGHT_POW = 1.6f;
	const Vector3 LAMP_COLOR = { 5.2f, 4.2f, 3.0f };
	const Vector3 LAMP_RED_COLOR = { 5.6f, 3.8f, 2.5f };
	const float LAMP_RANGE = 700.0f;
	const float LAMP_POW = 2.0f;
	const char* const LANTERN_FRAME_PATH = "Assets/modelData/Prop_Lantern.tkm";
	const char* const LANTERN_GLASS_PATH = "Assets/modelData/Prop_LanternGlass.tkm";
	const char* const LANTERN_ROPE_PATH = "Assets/modelData/Prop_LanternRope.tkm";
	const char* const EMISSIVE_SHADER_PATH = "Assets/shader/Emissive.fx";
	const float LANTERN_EMISSION = 1.6f;
	const float LANTERN_TOP = 35.0f;
	const float LANTERN_ROPE_MODEL_LENGTH = 100.0f;
	const float LANTERN_ROPE_DEFAULT_LENGTH = 200.0f;
	const float LANTERN_CEILING_RAY_LENGTH = 1200.0f;
	const Vector3 BARRIER_SIZE = { 40.0f, 1200.0f, 1200.0f };
	const char* const SKY_MODEL_PATH = "Assets/modelData/preset/sky.tkm";
	const char* const SKY_SHADER_PATH = "Assets/shader/SkyCubeMap.fx";
	const wchar_t* const SKY_TEXTURE_PATH = L"Assets/modelData/preset/skyCubeMapWild.dds";
	const float SKY_SCALE = 1800.0f;
	const float SKY_LUMINANCE = 1.0f;

	struct PropBoxSegment
	{
		float ax;
		float ay;
		float bx;
		float by;
	};
	struct PropBoxShape
	{
		const wchar_t* name;
		float height;
		float thickness;
		const PropBoxSegment* segments;
		int segmentCount;
		float jointOverlap;
	};
	const PropBoxSegment SANDBAG_STRAIGHT_SEGMENTS[] = {
		{ -160.0f, 0.0f, 160.0f, 0.0f },
	};
	const PropBoxSegment SANDBAG_ROUND_SEGMENTS[] = {
		{ -181.6f, 48.1f, -100.2f, -14.4f },
		{ -100.2f, -14.4f, 0.0f, -36.6f },
		{ 0.0f, -36.6f, 100.2f, -14.4f },
		{ 100.2f, -14.4f, 181.6f, 48.1f },
	};
	const PropBoxSegment SANDBAG_CORNER_SEGMENTS[] = {
		{ -115.0f, 0.0f, -5.0f, 100.0f },
		{ 6.0f, 95.0f, 115.0f, -115.0f },
	};
	const PropBoxSegment MILITARY_CRATE_SEGMENTS[] = {
		{ -62.1f, 0.0f, 62.1f, 0.0f },
	};
	const PropBoxSegment AMMO_CRATE_SEGMENTS[] = {
		{ -40.2f, 0.5f, 40.2f, 0.5f },
	};
	const PropBoxSegment HAND_TRUCK_SEGMENTS[] = {
		{ -29.7f, 0.0f, 29.7f, 0.0f },
	};
	const PropBoxSegment FIRE_PIT_SEGMENTS[] = {
		{ -55.0f, 0.0f, 55.0f, 0.0f },
	};
	const PropBoxSegment TABLE_SEGMENTS[] = {
		{ -45.8f, 0.0f, 45.8f, 0.0f },
	};
	const PropBoxSegment SHELF_SEGMENTS[] = {
		{ -68.7f, 0.0f, 68.7f, 0.0f },
	};
	const PropBoxSegment STOOL_SEGMENTS[] = {
		{ -28.0f, 0.0f, 28.0f, 0.0f },
	};
	const PropBoxSegment CLOTH_SEGMENTS[] = {
		{ -107.5f, 0.0f, 107.5f, 0.0f },
	};
	const PropBoxSegment CERAMIC_POT_SEGMENTS[] = {
		{ -25.0f, 0.0f, 25.0f, 0.0f },
	};
	const float SANDBAG_JOINT_OVERLAP = 0.5f;
	const PropBoxShape PROP_BOX_SHAPES[] = {
		{ L"Prop_SandbagStraight", 80.0f, 55.0f, SANDBAG_STRAIGHT_SEGMENTS, 1, SANDBAG_JOINT_OVERLAP },
		{ L"Prop_SandbagRound", 80.0f, 55.0f, SANDBAG_ROUND_SEGMENTS, 4, SANDBAG_JOINT_OVERLAP },
		{ L"Prop_SandbagCorner", 86.0f, 60.0f, SANDBAG_CORNER_SEGMENTS, 2, SANDBAG_JOINT_OVERLAP },
		{ L"Prop_MilitaryCrate", 46.4f, 52.0f, MILITARY_CRATE_SEGMENTS, 1, 0.0f },
		{ L"Prop_AmmoCrate", 27.6f, 45.0f, AMMO_CRATE_SEGMENTS, 1, 0.0f },
		{ L"Prop_HandTruck", 140.3f, 69.3f, HAND_TRUCK_SEGMENTS, 1, 0.0f },
		{ L"Prop_FirePit", 38.0f, 110.0f, FIRE_PIT_SEGMENTS, 1, 0.0f },
		{ L"Prop_Table", 53.3f, 44.0f, TABLE_SEGMENTS, 1, 0.0f },
		{ L"Prop_Shelf", 206.0f, 58.0f, SHELF_SEGMENTS, 1, 0.0f },
		{ L"Prop_Stool", 42.0f, 42.0f, STOOL_SEGMENTS, 1, 0.0f },
		{ L"Prop_Cloth", 200.0f, 14.0f, CLOTH_SEGMENTS, 1, 0.0f },
		{ L"Prop_CeramicPot", 37.0f, 50.0f, CERAMIC_POT_SEGMENTS, 1, 0.0f },
	};
	const wchar_t* const NO_COLLISION_PROPS[] = {
		L"Prop_AmmoBox",
		L"Prop_StickGrenade",
		L"Prop_Machete",
		L"Prop_BrassPot",
		L"Prop_EnamelPot",
		L"Prop_Bucket",
		L"Prop_Basket",
		L"Prop_Branches",
		L"Prop_Rifle",
		L"Prop_RifleLean",
		L"Prop_Saber",
		L"Prop_SaberLean",
		L"Prop_Rug",
		L"Prop_Blanket",
		L"Prop_Bedroll",
	};

	const float MAX_TO_WORLD = 1.071f;
	const float STAGE1_MOUTH_FLOOR_Z = -0.34f;
	const float STAGE2_MOUTH_FLOOR_Z = -10.43f;
	const Vector2 STAGE2_LAMPS_RAW[] = {
		{ -2800.0f, -100.0f },
		{ -1900.0f, -200.0f },
	};
	struct VistaConfig
	{
		const char* levelName;
		const char* floorPath;
		const char* wallPath;
		const char* gatePath;
		Vector2 offsetRaw;
		Vector2 mouthRaw;
		float mouthFloorZ;
		float otherMouthFloorZ;
		Vector2 corridorMouthRaw;
		float corridorFloorZ;
		float barrierSide;
		const Vector2* lampsRaw;
		int lampCount;
	};
	const VistaConfig VISTA_CONFIGS[] = {
		{ "Stage1.tkl", "Assets/modelData/Floor_Stage2.tkm", "Assets/modelData/Wall_Stage2.tkm", nullptr, { 8600.0f, 780.0f }, { 4700.0f, 480.0f },
			STAGE1_MOUTH_FLOOR_Z, STAGE2_MOUTH_FLOOR_Z, { 4700.0f, 0.0f }, 0.0f, 1.0f, STAGE2_LAMPS_RAW, 2 },
		{ "Stage2.tkl", "Assets/modelData/Floor_Stage1.tkm", "Assets/modelData/Wall_Stage1.tkm", "Assets/modelData/Gate_Stage1.tkm", { -8600.0f, -780.0f }, { -3900.0f, -300.0f },
			STAGE2_MOUTH_FLOOR_Z, STAGE1_MOUTH_FLOOR_Z, { -3900.0f, -780.0f }, -10.81f, -1.0f, nullptr, 0 },
	};
	const float VISTA_LAMP_HEIGHT = 235.0f;
	const Vector3 VISTA_BARRIER_SIZE = { 40.0f, 400.0f, 400.0f };
	const float VISTA_BARRIER_OUTSET = 35.0f;

	const char* const CAMPFIRE_FLAME_PATH = "Assets/modelData/MuzzleFlash.tkm";
	const float CAMPFIRE_EMISSION = 1.5f;
	const int CAMPFIRE_FLAME_NUM = 3;
	const float CAMPFIRE_FLAME_BASE_Y = 8.0f;
	const Vector3 CAMPFIRE_FLAME_SCALE = { 2.2f, 2.2f, 2.3f };
	const float CAMPFIRE_FLAME_TILT = 10.0f;
	const float CAMPFIRE_LIGHT_HEIGHT = 70.0f;
	const Vector3 CAMPFIRE_LIGHT_COLOR = { 3.2f, 2.0f, 1.0f };
	const float CAMPFIRE_LIGHT_RANGE = 380.0f;
	const float CAMPFIRE_LIGHT_POW = 2.0f;
	const float CAMPFIRE_FLICKER = 0.1f;
}

Stage::Stage()
{
}

Stage::~Stage()
{
	if (g_renderingEngine != nullptr) {
		g_renderingEngine->DisableDof();
	}
}

void Stage::Load(const char* levelFilePath)
{
	m_levelRender.Init(levelFilePath, [&](LevelObjectData& objData) {
		if (objData.EqualObjectName(L"PlayerStart")) {
			m_playerStartPosition = objData.position;
			return true;
		}
		if (objData.EqualObjectName(L"PlayerStartDive")) {
			m_playerStartPosition = objData.position;
			m_isPlayerStartDiving = true;
			return true;
		}
		if (objData.EqualObjectName(L"StageExit")) {
			m_exitPosition = objData.position;
			m_hasExit = true;
			return true;
		}
		if (objData.EqualObjectName(L"BossDoor")) {
			m_bossDoorPosition = objData.position;
			m_hasBossDoor = true;
			return true;
		}
		if (objData.EqualObjectName(L"BossStart")) {
			m_bossStartPosition = objData.position;
			m_hasBossStart = true;
			return true;
		}
		if (objData.EqualObjectName(L"StageBack")) {
			m_backPosition = objData.position;
			m_hasBack = true;
			return true;
		}
		if (objData.EqualObjectName(L"EntranceBarrier")) {
			InitBarrier(objData.position);
			return true;
		}
		if (objData.ForwardMatchName(L"Desert_")) {
			InitOutdoorModel(objData);
			return true;
		}
		if (objData.ForwardMatchName(L"Drape_")) {
			AddBoxProp(objData);
			return true;
		}
		if (IsBoxProp(objData.name)) {
			AddBoxProp(objData);
			return true;
		}
		if (objData.ForwardMatchName(L"Light_")) {
			AddPointLight(objData);
			return true;
		}
		if (objData.EqualObjectName(L"Campfire")) {
			AddCampfire(objData.position);
			return true;
		}
		return false;
	});
	InitPropGroups();
	InitVista(levelFilePath);
	InitSky();
	InitLighting();
	for (const Vector3& lampPosition : m_lampPositions) {
		AddLantern(lampPosition);
	}

}

void Stage::InitLighting()
{
	g_renderingEngine->SetAmbient(CAVE_AMBIENT);
	g_renderingEngine->EnableDof();
	if (!m_hasOutdoorModel) {
		ResetLighting();
		return;
	}
	Vector3 sunDirection = OUTDOOR_SUN_DIRECTION;
	sunDirection.Normalize();
	g_renderingEngine->SetDirectionLight(SUN_LIGHT_NO, sunDirection, OUTDOOR_SUN_COLOR);
	Vector3 outdoorParam = { m_outdoorStartX, OUTDOOR_BLEND_LENGTH, 1.0f };
	g_renderingEngine->SetDirectionLight(OUTDOOR_PARAM_LIGHT_NO, outdoorParam, OUTDOOR_AMBIENT);
}

void Stage::ResetLighting()
{
	g_renderingEngine->SetDirectionLight(SUN_LIGHT_NO, OUTDOOR_SUN_DIRECTION, Vector3::Zero);
	g_renderingEngine->SetDirectionLight(OUTDOOR_PARAM_LIGHT_NO, Vector3::Zero, Vector3::Zero);
}

void Stage::InitOutdoorModel(const LevelObjectData& objData)
{
	char modelPath[256];
	sprintf_s(modelPath, "Assets/modelData/%ls.tkm", objData.name);
	m_outdoorModel.Init(modelPath);
	m_outdoorModel.SetTRS(objData.position, objData.rotation, objData.scale);
	m_outdoorModel.Update();
	m_hasOutdoorModel = true;
}

void Stage::AddPointLight(const LevelObjectData& objData)
{
	auto light = std::make_unique<PointLight>();
	light->Init();
	light->SetPosition(objData.position);
	if (wcscmp(objData.name, L"Light_Daylight") == 0) {
		light->SetColor(DAYLIGHT_COLOR);
		light->SetRange(DAYLIGHT_RANGE);
		light->SetAffectPowParam(DAYLIGHT_POW);
	}
	else {
		light->SetColor(wcscmp(objData.name, L"Light_LampRed") == 0 ? LAMP_RED_COLOR : LAMP_COLOR);
		light->SetRange(LAMP_RANGE);
		light->SetAffectPowParam(LAMP_POW);
		m_lampPositions.push_back(objData.position);
	}
	light->Update();
	m_pointLights.push_back(std::move(light));
}

void Stage::AddLantern(const Vector3& position)
{
	auto lantern = std::make_unique<Lantern>();

	lantern->frame.Init(LANTERN_FRAME_PATH);
	lantern->frame.SetShadowCasterFlag(false);
	lantern->frame.SetPosition(position);
	lantern->frame.Update();

	m_lanternEmission = LANTERN_EMISSION;
	ModelInitData glassData;
	glassData.m_tkmFilePath = LANTERN_GLASS_PATH;
	glassData.m_fxFilePath = EMISSIVE_SHADER_PATH;
	glassData.m_vsEntryPointFunc = "VSMain";
	glassData.m_psEntryPointFunc = "PSMain";
	glassData.m_expandConstantBuffer = &m_lanternEmission;
	glassData.m_expandConstantBufferSize = sizeof(m_lanternEmission);
	lantern->glass.InitForwardRendering(glassData);
	lantern->glass.SetShadowCasterFlag(false);
	lantern->glass.SetPosition(position);
	lantern->glass.Update();

	Vector3 ropeBottom = position;
	ropeBottom.y += LANTERN_TOP;
	Vector3 rayEnd = ropeBottom;
	rayEnd.y += LANTERN_CEILING_RAY_LENGTH;
	float ropeLength = LANTERN_ROPE_DEFAULT_LENGTH;
	Vector3 hitPosition;
	if (PhysicsWorld::GetInstance()->RayTest(ropeBottom, rayEnd, hitPosition)) {
		ropeLength = hitPosition.y - ropeBottom.y;
	}
	lantern->rope.Init(LANTERN_ROPE_PATH);
	lantern->rope.SetShadowCasterFlag(false);
	lantern->rope.SetPosition(ropeBottom);
	lantern->rope.SetScale({ 1.0f, ropeLength / LANTERN_ROPE_MODEL_LENGTH, 1.0f });
	lantern->rope.Update();

	m_lanterns.push_back(std::move(lantern));
}

void Stage::InitVista(const char* levelFilePath)
{
	const VistaConfig* config = nullptr;
	for (const VistaConfig& candidate : VISTA_CONFIGS) {
		if (strstr(levelFilePath, candidate.levelName) != nullptr) {
			config = &candidate;
			break;
		}
	}
	if (config == nullptr) {
		return;
	}
	m_vista = std::make_unique<Vista>();
	float offsetY = config->mouthFloorZ - config->otherMouthFloorZ;
	Vector3 offset = { config->offsetRaw.x * MAX_TO_WORLD, offsetY, -config->offsetRaw.y * MAX_TO_WORLD };
	m_vista->floor.Init(config->floorPath);
	m_vista->wall.Init(config->wallPath);
	m_vista->hasGate = config->gatePath != nullptr;
	if (m_vista->hasGate) {
		m_vista->gate.Init(config->gatePath);
	}
	for (ModelRender* model : { &m_vista->floor, &m_vista->wall, &m_vista->gate }) {
		if (model == &m_vista->gate && !m_vista->hasGate) {
			continue;
		}
		model->SetShadowCasterFlag(false);
		model->SetPosition(offset);
		model->Update();
	}
	m_vista->mouth = { config->mouthRaw.x * MAX_TO_WORLD, config->mouthFloorZ, -config->mouthRaw.y * MAX_TO_WORLD };
	Vector3 corridorMouth = { config->corridorMouthRaw.x * MAX_TO_WORLD, config->corridorFloorZ, -config->corridorMouthRaw.y * MAX_TO_WORLD };

	const Vector3* barrierMouths[] = { &m_vista->mouth, &corridorMouth };
	for (int i = 0; i < 2; i++) {
		m_vista->barrierColliders[i].Create(VISTA_BARRIER_SIZE);
		RigidBodyInitData barrierData;
		barrierData.collider = &m_vista->barrierColliders[i];
		barrierData.mass = 0.0f;
		barrierData.pos = *barrierMouths[i];
		barrierData.pos.x += (VISTA_BARRIER_OUTSET + VISTA_BARRIER_SIZE.x * 0.5f) * config->barrierSide;
		barrierData.pos.y += VISTA_BARRIER_SIZE.y * 0.5f - 50.0f;
		m_vista->barrierRigidBodies[i].Init(barrierData);
	}

	for (int i = 0; i < config->lampCount; i++) {
		const Vector2& lampRaw = config->lampsRaw[i];
		Vector3 position = {
			(lampRaw.x + config->offsetRaw.x) * MAX_TO_WORLD,
			VISTA_LAMP_HEIGHT + offsetY,
			-(lampRaw.y + config->offsetRaw.y) * MAX_TO_WORLD,
		};
		auto light = std::make_unique<PointLight>();
		light->Init();
		light->SetPosition(position);
		light->SetColor(LAMP_COLOR);
		light->SetRange(LAMP_RANGE);
		light->SetAffectPowParam(LAMP_POW);
		light->Update();
		m_vista->lights.push_back(std::move(light));
		AddLantern(position);
	}
}

void Stage::AddCampfire(const Vector3& position)
{
	auto campfire = std::make_unique<Campfire>();
	campfire->position = position;
	campfire->phase = static_cast<float>(m_campfires.size()) * 2.7f;
	m_campfireEmission = CAMPFIRE_EMISSION;
	for (int i = 0; i < CAMPFIRE_FLAME_NUM; i++) {
		ModelInitData initData;
		initData.m_tkmFilePath = CAMPFIRE_FLAME_PATH;
		initData.m_fxFilePath = EMISSIVE_SHADER_PATH;
		initData.m_vsEntryPointFunc = "VSMain";
		initData.m_psEntryPointFunc = "PSMain";
		initData.m_expandConstantBuffer = &m_campfireEmission;
		initData.m_expandConstantBufferSize = sizeof(m_campfireEmission);
		initData.m_alphaBlendMode = AlphaBlendMode_Add;
		initData.m_isDepthWrite = false;
		initData.m_cullMode = D3D12_CULL_MODE_NONE;
		campfire->flames[i].InitForwardRendering(initData);
		campfire->flames[i].SetShadowCasterFlag(false);
	}
	campfire->light = std::make_unique<PointLight>();
	campfire->light->Init();
	Vector3 lightPosition = position;
	lightPosition.y += CAMPFIRE_LIGHT_HEIGHT;
	campfire->light->SetPosition(lightPosition);
	campfire->light->SetColor(CAMPFIRE_LIGHT_COLOR);
	campfire->light->SetRange(CAMPFIRE_LIGHT_RANGE);
	campfire->light->SetAffectPowParam(CAMPFIRE_LIGHT_POW);
	campfire->light->Update();
	m_campfires.push_back(std::move(campfire));
	UpdateCampfires(0.0f);
}

void Stage::UpdateCampfires(float deltaTime)
{
	for (auto& campfire : m_campfires) {
		campfire->phase += deltaTime;
		float t = campfire->phase;
		float flicker = (sinf(t * 13.0f) + sinf(t * 7.3f + 1.0f) * 0.7f + sinf(t * 21.0f + 2.0f) * 0.4f) / 2.1f;
		for (int i = 0; i < CAMPFIRE_FLAME_NUM; i++) {
			float offset = static_cast<float>(i) * 2.1f;
			float wave = sinf(t * (9.0f + i * 2.3f) + offset);
			float stretch = 1.0f + 0.22f * wave + 0.1f * sinf(t * 17.0f + offset * 1.7f);
			float width = 1.0f - 0.12f * wave;
			Quaternion up;
			up.SetRotationDegX(-90.0f + CAMPFIRE_FLAME_TILT * sinf(t * 3.1f + offset));
			Quaternion yaw;
			yaw.SetRotationDegY(120.0f * i + 25.0f * sinf(t * 1.7f + offset));
			Quaternion rotation;
			rotation.Multiply(up, yaw);
			Vector3 flamePosition = campfire->position;
			flamePosition.y += CAMPFIRE_FLAME_BASE_Y;
			flamePosition.x += 6.0f * sinf(t * 2.3f + offset);
			flamePosition.z += 6.0f * cosf(t * 1.9f + offset);
			ModelRender& flame = campfire->flames[i];
			flame.SetPosition(flamePosition);
			flame.SetRotation(rotation);
			flame.SetScale({ CAMPFIRE_FLAME_SCALE.x * width, CAMPFIRE_FLAME_SCALE.y * width, CAMPFIRE_FLAME_SCALE.z * stretch });
			flame.Update();
		}
		campfire->light->SetColor(CAMPFIRE_LIGHT_COLOR * (1.0f + CAMPFIRE_FLICKER * flicker));
		campfire->light->Update();
	}
}

bool Stage::IsBoxProp(const wchar_t* name)
{
	for (const PropBoxShape& shape : PROP_BOX_SHAPES) {
		if (wcscmp(name, shape.name) == 0) {
			return true;
		}
	}
	for (const wchar_t* propName : NO_COLLISION_PROPS) {
		if (wcscmp(name, propName) == 0) {
			return true;
		}
	}
	return false;
}

void Stage::AddBoxProp(const LevelObjectData& objData)
{
	const PropBoxShape* shape = nullptr;
	for (const PropBoxShape& candidate : PROP_BOX_SHAPES) {
		if (wcscmp(objData.name, candidate.name) == 0) {
			shape = &candidate;
			break;
		}
	}
	PropGroup* group = nullptr;
	for (auto& candidate : m_propGroups) {
		if (candidate->name == objData.name) {
			group = candidate.get();
			break;
		}
	}
	if (group == nullptr) {
		m_propGroups.push_back(std::make_unique<PropGroup>());
		group = m_propGroups.back().get();
		group->name = objData.name;
	}
	PropInstance instance;
	instance.position = objData.position;
	instance.rotation = objData.rotation;
	instance.scale = objData.scale;
	group->instances.push_back(instance);

	if (shape != nullptr) {
		float height = shape->height * objData.scale.y;
		for (int i = 0; i < shape->segmentCount; i++) {
			const PropBoxSegment& segment = shape->segments[i];
			Vector3 a = { segment.ax * objData.scale.x, 0.0f, -segment.ay * objData.scale.z };
			Vector3 b = { segment.bx * objData.scale.x, 0.0f, -segment.by * objData.scale.z };
			Vector3 direction = b - a;
			float length = direction.Length() + shape->thickness * shape->jointOverlap;
			Quaternion rotation;
			rotation.SetRotation(Vector3::AxisY, atan2f(-direction.z, direction.x));
			rotation.Multiply(objData.rotation);

			Vector3 center = (a + b) * 0.5f;
			center.y = height * 0.5f;
			objData.rotation.Apply(center);
			center += objData.position;

			auto collider = std::make_unique<BoxCollider>();
			collider->Create({ length, height, shape->thickness * objData.scale.x });
			RigidBodyInitData initData;
			initData.collider = collider.get();
			initData.mass = 0.0f;
			initData.pos = center;
			initData.rot = rotation;
			auto rigidBody = std::make_unique<RigidBody>();
			rigidBody->Init(initData);
			m_propColliders.push_back(std::move(collider));
			m_propRigidBodies.push_back(std::move(rigidBody));
		}
	}
}

void Stage::InitPropGroups()
{
	for (auto& group : m_propGroups) {
		char modelPath[256];
		sprintf_s(modelPath, "Assets/modelData/%ls.tkm", group->name.c_str());
		int count = static_cast<int>(group->instances.size());
		if (count == 1) {
			const PropInstance& instance = group->instances[0];
			group->model.Init(modelPath);
			group->model.SetTRS(instance.position, instance.rotation, instance.scale);
			group->model.Update();
			continue;
		}
		group->model.Init(modelPath, nullptr, 0, enModelUpAxisZ, true, count);
	}
}

void Stage::InitBarrier(const Vector3& position)
{
	m_outdoorStartX = position.x;
	m_barrierCollider.Create(BARRIER_SIZE);
	RigidBodyInitData initData;
	initData.collider = &m_barrierCollider;
	initData.mass = 0.0f;
	initData.pos = position;
	initData.pos.y += BARRIER_SIZE.y * 0.5f;
	m_barrierRigidBody.Init(initData);
}

void Stage::InitSky()
{
	m_skyTexture.InitFromDDSFile(SKY_TEXTURE_PATH);
	m_skyLuminance = SKY_LUMINANCE;

	ModelInitData initData;
	initData.m_tkmFilePath = SKY_MODEL_PATH;
	initData.m_fxFilePath = SKY_SHADER_PATH;
	initData.m_vsEntryPointFunc = "VSMain";
	initData.m_psEntryPointFunc = "PSMain";
	initData.m_expandShaderResoruceView[0] = &m_skyTexture;
	initData.m_expandConstantBuffer = &m_skyLuminance;
	initData.m_expandConstantBufferSize = sizeof(m_skyLuminance);
	m_skyModel.InitForwardRendering(initData);
	m_skyModel.SetShadowCasterFlag(false);
	m_skyModel.SetScale({ SKY_SCALE, SKY_SCALE, SKY_SCALE });
	m_skyModel.Update();
}

void Stage::Update()
{
	m_levelRender.Update();
	m_skyModel.SetPosition(g_camera3D->GetPosition());
	m_skyModel.Update();
	for (auto& light : m_pointLights) {
		light->Update();
	}
	for (auto& group : m_propGroups) {
		if (group->instances.size() <= 1) {
			continue;
		}
		int instanceNo = 0;
		for (const PropInstance& instance : group->instances) {
			group->model.UpdateInstancingData(instanceNo, instance.position, instance.rotation, instance.scale);
			instanceNo++;
		}
	}
	UpdateCampfires(g_gameTime->GetFrameDeltaTime());
	if (m_vista != nullptr) {
		for (auto& light : m_vista->lights) {
			light->Update();
		}
	}
}

void Stage::Render(RenderContext& rc)
{
	m_levelRender.Draw(rc);
	for (auto& group : m_propGroups) {
		group->model.Draw(rc);
	}
	for (auto& lantern : m_lanterns) {
		lantern->frame.Draw(rc);
		lantern->glass.Draw(rc);
		lantern->rope.Draw(rc);
	}
	for (auto& campfire : m_campfires) {
		for (auto& flame : campfire->flames) {
			flame.Draw(rc);
		}
	}
	if (m_hasOutdoorModel) {
		g_renderingEngine->AddRenderObject(&m_outdoorModel);
	}
	if (m_vista != nullptr) {
		g_renderingEngine->AddRenderObject(&m_vista->floor);
		g_renderingEngine->AddRenderObject(&m_vista->wall);
		if (m_vista->hasGate) {
			g_renderingEngine->AddRenderObject(&m_vista->gate);
		}
	}
	m_skyModel.Draw(rc);
}
