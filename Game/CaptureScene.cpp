#include "stdafx.h"
#include "CaptureScene.h"
#include "Stage.h"
#include "GameFlow.h"
#include "ObjectNames.h"
#include "Title.h"
#include "Fade.h"
#include "Game.h"
#include "Boss.h"
#include "EnemyBase.h"
#include "Player.h"
#include "Rocket.h"
#include "PlayerUI.h"
#include "EffectManager.h"
#include <fstream>

namespace
{
	const wchar_t* const CAPTURE_ARG = L"-capture";
	const wchar_t* const DELAY_ARG = L"-delay";
	const wchar_t* const SHIELD_MOUNT_BONE = L"ShieldMount";
	const char* const SHIELD_MODEL_PATH = "Assets/modelData/Prop_RiotShield.tkm";
	const char* const CLIP_NAMES[] = { "Idle", "Walk", "Shoot", "Death", "Look", "Aim", "AimWalk", "Run", "Back", "StrafeL", "StrafeR", "Hit", "AimIdle", "CrouchAim" };
	const float CAMERA_NEAR = 0.5f;
	const float CAMERA_FAR = 20000.0f;
	const float FLOOR_RAY_LENGTH = 3000.0f;
	const wchar_t* const PATH_FILE = L"Capture\\path.txt";
	const int PATH_START_WAIT = 60;
	const int PATH_FRAME_WAIT = 1;
	const float PATH_VIDEO_FPS = 30.0f;
	const float SUBJECT_OFFSET = 180.0f;
	const float SETTLE_TIME = 0.4f;
	const Vector3 FILL_LIGHT_OFFSET = { 0.0f, 260.0f, 120.0f };
	const Vector3 FILL_LIGHT_COLOR = { 2.2f, 2.0f, 1.8f };
	const float FILL_LIGHT_RANGE = 700.0f;
	const float CLEAR_KILL_TIME = 6.0f;
	const float CLEAR_SHOT_OFFSETS[] = { 0.05f, 0.3f, 0.6f, 1.0f, 1.5f, 2.0f, 2.5f, 3.0f, 3.5f, 4.0f, 5.0f, 7.0f };
	const float BOSS_BREAK_TIME = 5.0f;
	const float BOSS_BREAK_SHOT_OFFSETS[] = { 0.2f, 0.6f, 1.0f, 1.4f, 1.6f, 1.9f, 2.2f, 2.5f, 2.9f, 3.4f, 4.0f, 4.6f, 5.2f, 6.0f, 8.0f, 10.0f, 12.0f, 14.0f, 16.0f, 18.0f, 20.0f, 22.0f, 24.0f, 26.0f, 28.0f, 30.0f };	const float ROCKET_FIRE_TIME = 2.0f;
	const float ROCKET_SHOT_TIMES[] = { 2.15f, 2.3f };
	const Vector3 STAGE1_GATE_POSITION = { 3580.0f, 0.0f, 0.0f };
	const Vector3 BOSS_ROOM_GATE_POSITION = { -1960.0f, 8.0f, 0.0f };
	const Vector3 BOSS_GATE_VIEWS[] = {
		{ -700.0f, 150.0f, 0.0f },
		{ -380.0f, 150.0f, 160.0f },
		{ -160.0f, 150.0f, -210.0f },
		{ -1400.0f, 170.0f, 120.0f },
		{ -60.0f, 120.0f, 0.0f },
	};
	const float EXPLOSION_SHOT_OFFSETS[] = { 0.02f, 0.05f, 0.08f, 0.12f, 0.18f, 0.25f, 0.35f, 0.5f, 0.8f, 1.2f, 1.8f, 2.6f, 3.6f };
	const Vector3 ROCKET_START_OFFSET = { -380.0f, 150.0f, -60.0f };
	const Vector3 ROCKET_DIRECTION = { 1.0f, -0.28f, 0.0f };
	const Vector3 ROCKET_CAMERA_OFFSET = { 0.0f, 170.0f, 330.0f };
	const Vector3 ROCKET_TARGET_OFFSET = { 0.0f, 90.0f, 0.0f };

	std::wstring GetArgAfter(const std::wstring& commandLine, const wchar_t* key)
	{
		size_t pos = commandLine.find(key);
		if (pos == std::wstring::npos) {
			return L"";
		}
		pos += wcslen(key);
		while (pos < commandLine.size() && commandLine[pos] == L' ') {
			pos++;
		}
		size_t end = commandLine.find(L' ', pos);
		return commandLine.substr(pos, end == std::wstring::npos ? std::wstring::npos : end - pos);
	}

	BOOL CALLBACK FindThreadWindow(HWND hwnd, LPARAM param)
	{
		if (IsWindowVisible(hwnd) && GetWindow(hwnd, GW_OWNER) == nullptr && (GetWindowLongW(hwnd, GWL_STYLE) & WS_CAPTION) == WS_CAPTION) {
			*reinterpret_cast<HWND*>(param) = hwnd;
			return FALSE;
		}
		return TRUE;
	}
}

bool CaptureScene::IsRequested()
{
	return std::wstring(GetCommandLineW()).find(CAPTURE_ARG) != std::wstring::npos;
}

std::wstring CaptureScene::GetSubject()
{
	std::wstring subject = GetArgAfter(GetCommandLineW(), CAPTURE_ARG);
	return subject.empty() ? L"shield" : subject;
}

CaptureScene::CaptureScene()
{
}

CaptureScene::~CaptureScene()
{
	if (m_stage != nullptr) {
		DeleteGO(m_stage);
	}
}

bool CaptureScene::Start()
{
	m_subject = GetSubject();
	std::wstring delay = GetArgAfter(GetCommandLineW(), DELAY_ARG);
	if (!delay.empty()) {
		m_elapsed = -static_cast<float>(_wtof(delay.c_str()));
	}
	m_outputDir = L"Capture\\" + m_subject + L"\\";
	CreateDirectoryW(L"Capture", nullptr);
	CreateDirectoryW(m_outputDir.c_str(), nullptr);

	if (m_subject == L"title") {
		m_isTimed = true;
		m_timedShots = { 3.0f, 8.0f, 13.0f, 18.0f, 23.0f, 28.0f };
		return true;
	}
	if (m_subject == L"clear") {
		m_isTimed = true;
		m_killTime = CLEAR_KILL_TIME;
		for (float offset : CLEAR_SHOT_OFFSETS) {
			m_timedShots.push_back(CLEAR_KILL_TIME + offset);
		}
		GameFlow* flow = GameFlow::Get();
		flow->StartNewGame();
		flow->ClearCurrentStage(0.0f);
		flow->ClearCurrentStage(0.0f);
		NewGO<Game>(0, ObjectName::GAME);
		return true;
	}
	if (m_subject == L"gameover") {
		m_isTimed = true;
		m_killTime = CLEAR_KILL_TIME;
		for (float offset : CLEAR_SHOT_OFFSETS) {
			m_timedShots.push_back(CLEAR_KILL_TIME + offset);
		}
		GameFlow::Get()->StartNewGame();
		NewGO<Game>(0, ObjectName::GAME);
		return true;
	}
	if (m_subject == L"stage2") {
		m_isTimed = true;
		m_stageMoveTimes = { 4.0f, 11.0f, 18.0f };
		m_timedShots = { 3.0f, 9.5f, 16.5f, 23.5f };
		GameFlow::Get()->StartNewGame();
		NewGO<Game>(0, ObjectName::GAME);
		return true;
	}
	if (m_subject == L"bossbreak") {
		m_isTimed = true;
		m_bossBreakTime = BOSS_BREAK_TIME;
		m_timedShots = { 2.0f, 4.0f };
		for (float offset : BOSS_BREAK_SHOT_OFFSETS) {
			m_timedShots.push_back(BOSS_BREAK_TIME + offset);
		}
		GameFlow* flow = GameFlow::Get();
		flow->StartNewGame();
		flow->ClearCurrentStage(0.0f);
		flow->ClearCurrentStage(0.0f);
		NewGO<Game>(0, ObjectName::GAME);
		return true;
	}
	if (m_subject == L"objective") {
		m_isTimed = true;
		m_objectiveKillTime = 4.0f;
		m_objectiveKeyTime = 5.5f;
		m_timedShots = { 3.0f, 4.1f, 4.5f, 5.0f, 5.7f, 6.5f };
		GameFlow::Get()->StartNewGame();
		NewGO<Game>(0, ObjectName::GAME);
		return true;
	}
	if (m_subject == L"damage") {
		m_isTimed = true;
		m_damageHitTime = 3.0f;
		m_timedShots = { 3.2f, 3.65f, 4.15f, 4.6f, 5.1f, 5.6f };
		GameFlow::Get()->StartNewGame();
		NewGO<Game>(0, ObjectName::GAME);
		return true;
	}
	if (m_subject == L"fade") {
		m_isTimed = true;
		m_timedShots = { 2.0f };
		Fade::Get()->StartFadeOut(0.5f, { 0.11f, 0.08f, 0.045f }, L"移動中...");
		return true;
	}

	m_stage = NewGO<Stage>(0, ObjectName::STAGE);
	int captureStage = 0;
	if (m_subject == L"bossgate" || m_subject == L"path2") {
		captureStage = 1;
	}
	if (m_subject == L"roomgate") {
		captureStage = 2;
	}
	m_stage->Load(GameFlow::GetLevelPath(captureStage));
	g_camera3D->SetNear(CAMERA_NEAR);
	g_camera3D->SetFar(CAMERA_FAR);
	g_camera3D->SetUp(Vector3::Up);

	if (m_subject == L"path" || m_subject == L"path2") {
		m_isPath = true;
		m_pathWait = PATH_START_WAIT;
		g_gameTime->EnableFixedFrameDeltaTime(1.0f / (PATH_VIDEO_FPS * (PATH_FRAME_WAIT + 1)));
		if (!LoadPathShots()) {
			PostQuitMessage(0);
			return true;
		}
		SetPathCamera();
		return true;
	}

	m_center = m_stage->GetPlayerStartPosition();
	const std::vector<Vector3>& lamps = m_stage->GetLampPositions();
	if (lamps.size() >= 2) {
		Vector3 top = lamps[1];
		top.x += SUBJECT_OFFSET;
		Vector3 bottom = top;
		bottom.y -= FLOOR_RAY_LENGTH;
		Vector3 hitPos;
		if (PhysicsWorld::GetInstance()->RayTest(top, bottom, hitPos)) {
			m_center = hitPos;
		}
	}

	if (m_subject == L"bossgate" || m_subject == L"gate1" || m_subject == L"roomgate") {
		m_isTimed = true;
		Vector3 door = m_subject == L"gate1" ? STAGE1_GATE_POSITION : m_stage->GetBossDoorPosition();
		float side = 1.0f;
		if (m_subject == L"roomgate") {
			door = BOSS_ROOM_GATE_POSITION;
			side = -1.0f;
		}
		Vector3 target = door + Vector3(80.0f * side, 140.0f, 0.0f);
		for (const Vector3& offset : BOSS_GATE_VIEWS) {
			m_views.push_back({ door + Vector3(offset.x * side, offset.y, offset.z), target });
		}
		for (size_t i = 0; i < m_views.size(); i++) {
			m_timedShots.push_back(2.0f + i * 1.0f);
		}
		g_camera3D->SetPosition(m_views[0].first);
		g_camera3D->SetTarget(m_views[0].second);
		return true;
	}
	if (m_subject == L"rocket") {
		m_isTimed = true;
		m_rocketTime = ROCKET_FIRE_TIME;
		for (float time : ROCKET_SHOT_TIMES) {
			m_timedShots.push_back(time);
		}
		NewGO<EffectManager>(0, ObjectName::EFFECT_MANAGER);
		g_camera3D->SetPosition(m_center + ROCKET_CAMERA_OFFSET);
		g_camera3D->SetTarget(m_center + ROCKET_TARGET_OFFSET);
		return true;
	}
	InitSubject();
	BuildShots();

	m_fillLight = std::make_unique<PointLight>();
	m_fillLight->Init();
	m_fillLight->SetPosition(m_center + FILL_LIGHT_OFFSET);
	m_fillLight->SetColor(FILL_LIGHT_COLOR);
	m_fillLight->SetRange(FILL_LIGHT_RANGE);
	m_fillLight->SetAffectPowParam(1.5f);
	m_fillLight->Update();
	return true;
}

bool CaptureScene::LoadPathShots()
{
	std::ifstream stream(PATH_FILE);
	PathShot shot;
	while (stream >> shot.frameNum) {
		for (int i = 0; i < 2; i++) {
			stream >> shot.eye[i].x >> shot.eye[i].y >> shot.eye[i].z;
			stream >> shot.target[i].x >> shot.target[i].y >> shot.target[i].z;
		}
		if (!stream) {
			break;
		}
		m_pathShots.push_back(shot);
	}
	return !m_pathShots.empty();
}

void CaptureScene::SetPathCamera()
{
	const PathShot& shot = m_pathShots[m_pathShotIndex];
	float rate = static_cast<float>(m_pathFrame) / static_cast<float>(max(shot.frameNum - 1, 1));
	g_camera3D->SetPosition(shot.eye[0] + (shot.eye[1] - shot.eye[0]) * rate);
	g_camera3D->SetTarget(shot.target[0] + (shot.target[1] - shot.target[0]) * rate);
	g_camera3D->SetUp(Vector3::Up);
}

void CaptureScene::UpdatePath()
{
	if (m_pathShotIndex >= static_cast<int>(m_pathShots.size())) {
		return;
	}
	if (m_pathWait > 0) {
		m_pathWait--;
		return;
	}
	wchar_t name[64];
	swprintf_s(name, L"%02d_%04d.bmp", m_pathShotIndex, m_pathFrame);
	SaveWindowImage(m_outputDir + name);

	m_pathWait = PATH_FRAME_WAIT;
	m_pathFrame++;
	if (m_pathFrame >= m_pathShots[m_pathShotIndex].frameNum) {
		m_pathFrame = 0;
		m_pathShotIndex++;
		if (m_pathShotIndex >= static_cast<int>(m_pathShots.size())) {
			PostQuitMessage(0);
			return;
		}
	}
	SetPathCamera();
}

void CaptureScene::InitSubject()
{
	bool isShield = m_subject == L"shield";
	bool isCaptain = m_subject == L"captain";
	std::string prefix = isShield ? "SwatShield_" : (isCaptain ? "Captain_" : "Swat_");
	for (int i = 0; i < enClip_Num; i++) {
		std::string name = CLIP_NAMES[i];
		if (isShield && i > enClip_AimWalk) {
			name = i <= enClip_StrafeR ? "AimWalk" : "Aim";
		}
		std::string path = "Assets/animData/" + prefix + name + ".tka";
		m_clips[i].Load(path.c_str());
		m_clips[i].SetLoopFlag(i != enClip_Shoot && i != enClip_Death && i != enClip_Hit);
	}
	m_model.Init(isShield ? "Assets/modelData/SwatShield.tkm" : (isCaptain ? "Assets/modelData/CaptainMesh.tkm" : "Assets/modelData/SwatSoldier.tkm"), m_clips, enClip_Num);
	float scale = 1.0f;
	m_model.SetPosition(m_center);
	m_model.SetScale({ scale, scale, scale });
	m_model.Update();
	if (isShield) {
		m_hasShield = true;
		m_shield.Init(SHIELD_MODEL_PATH);
		m_shieldMountBoneId = m_model.FindBoneID(SHIELD_MOUNT_BONE);
	}
}

void CaptureScene::BuildShots()
{
	struct Pose
	{
		EnClip clip;
		float time;
		const wchar_t* name;
	};
	const Pose poses[] = {
		{ enClip_Aim, 0.5f, L"aim" },
		{ enClip_Shoot, 0.07f, L"shoot" },
		{ enClip_Walk, 0.27f, L"walk" },
		{ enClip_Walk, 0.8f, L"walkb" },
		{ enClip_AimWalk, 0.27f, L"aimwalk" },
		{ enClip_Run, 0.2f, L"run" },
		{ enClip_Back, 0.4f, L"back" },
		{ enClip_StrafeL, 0.3f, L"strafel" },
		{ enClip_StrafeR, 0.4f, L"strafer" },
		{ enClip_Hit, 0.25f, L"hit" },
		{ enClip_AimIdle, 0.5f, L"aimidle" },
		{ enClip_CrouchAim, 0.5f, L"crouchaim" },
		{ enClip_Idle, 0.5f, L"idle" },
	};
	struct View
	{
		float angle;
		float distance;
		float eye;
		float target;
		const wchar_t* name;
	};
	const View views[] = {
		{ 0.0f, 300.0f, 140.0f, 100.0f, L"front" },
		{ 45.0f, 300.0f, 140.0f, 100.0f, L"frontright" },
		{ 90.0f, 300.0f, 120.0f, 100.0f, L"right" },
		{ 270.0f, 300.0f, 120.0f, 100.0f, L"left" },
		{ 160.0f, 300.0f, 140.0f, 100.0f, L"back" },
		{ 20.0f, 60.0f, 480.0f, 60.0f, L"top" },
	};
	for (const Pose& pose : poses) {
		for (const View& view : views) {
			m_shots.push_back({ pose.clip, pose.time, view.angle, view.distance, view.eye, view.target, std::wstring(pose.name) + L"_" + view.name });
		}
	}
}

void CaptureScene::SetCamera(const Shot& shot)
{
	float rad = Math::DegToRad(shot.angle);
	Vector3 eye = m_center + Vector3(sinf(rad), 0.0f, cosf(rad)) * shot.distance;
	eye.y = m_center.y + shot.eyeHeight;
	Vector3 target = m_center;
	target.y += shot.targetHeight;
	g_camera3D->SetPosition(eye);
	g_camera3D->SetTarget(target);
	g_camera3D->SetUp(Vector3::Up);
}

void CaptureScene::BeginShot()
{
	const Shot& shot = m_shots[m_shotIndex];
	m_model.PlayAnimation(shot.clip, 0.0f);
	m_model.SetAnimationSpeed(1.0f);
	SetCamera(shot);
	m_phase = 0;
	m_timer = 0.0f;
}

void CaptureScene::UpdateShield()
{
	if (!m_hasShield) {
		return;
	}
	Vector3 position = m_center;
	if (m_shieldMountBoneId >= 0) {
		const Matrix& world = m_model.GetBone(m_shieldMountBoneId)->GetWorldMatrix();
		position = { world.m[3][0], world.m[3][1], world.m[3][2] };
	}
	m_shield.SetPosition(position);
	m_shield.SetRotation(Quaternion::Identity);
	m_shield.Update();
}

void CaptureScene::Update()
{
	float deltaTime = g_gameTime->GetFrameDeltaTime();
	if (m_isPath) {
		UpdatePath();
		return;
	}
	if (m_isTimed) {
		m_elapsed += min(deltaTime, 0.1f);
		if (m_killTime > 0.0f && m_elapsed >= m_killTime) {
			m_killTime = 0.0f;
			Player* player = FindGO<Player>(ObjectName::PLAYER);
			if (m_subject == L"gameover" && player != nullptr) {
				player->Damage(100000);
			}
			QueryGOs<EnemyBase>(ObjectName::ENEMY, [](EnemyBase* enemy) {
				if (dynamic_cast<Boss*>(enemy) != nullptr) {
					enemy->Damage(100000, Vector3::AxisZ);
				}
				return true;
			});
		}
		if ((m_bossBreakTime > 0.0f && m_elapsed < m_bossBreakTime) || (m_subject == L"clear" && m_killTime > 0.0f)) {
			Player* player = FindGO<Player>(ObjectName::PLAYER);
			if (player != nullptr) {
				player->SetCutscene(true);
			}
		}
		if (m_bossBreakTime > 0.0f && m_elapsed >= m_bossBreakTime) {
			m_bossBreakTime = 0.0f;
			QueryGOs<EnemyBase>(ObjectName::ENEMY, [](EnemyBase* enemy) {
				if (dynamic_cast<Boss*>(enemy) != nullptr) {
					enemy->Damage(enemy->GetMaxHp() / 2, Vector3::AxisZ);
				}
				return true;
			});
		}
		if (m_objectiveKillTime > 0.0f && m_elapsed >= m_objectiveKillTime) {
			m_objectiveKillTime = 0.0f;
			QueryGOs<EnemyBase>(ObjectName::ENEMY, [](EnemyBase* enemy) {
				enemy->Damage(100000, Vector3::AxisZ);
				return true;
			});
		}
		if (m_damageHitTime > 0.0f && m_elapsed >= m_damageHitTime) {
			PlayerUI* playerUI = FindGO<PlayerUI>(ObjectName::PLAYER_UI);
			if (playerUI != nullptr) {
				Vector3 forward = g_camera3D->GetForward();
				Vector3 right = { forward.z, 0.0f, -forward.x };
				right.Normalize();
				Vector3 center = g_camera3D->GetPosition() + g_camera3D->GetForward() * 600.0f;
				playerUI->NotifyHit(&m_damageHitTime, center - right * 150.0f, 10, false);
				if (m_damageHits % 2 == 0) {
					playerUI->NotifyHit(&m_damageHits, center + right * 150.0f, 12, false);
				}
			}
			m_damageHits++;
			m_damageHitTime = m_damageHits < 8 ? m_damageHitTime + 0.15f : 0.0f;
		}
		if (m_objectiveKeyTime > 0.0f && m_elapsed >= m_objectiveKeyTime) {
			m_objectiveKeyTime = 0.0f;
			GameFlow::Get()->SetHasKey(true);
		}
		if (m_stageMoveIndex < static_cast<int>(m_stageMoveTimes.size()) && m_elapsed >= m_stageMoveTimes[m_stageMoveIndex]) {
			Game* game = FindGO<Game>(ObjectName::GAME);
			if (game != nullptr) {
				game->StartStageMove(m_stageMoveIndex % 2 == 1);
			}
			m_stageMoveIndex++;
		}
		if (m_rocketTime > 0.0f && m_elapsed >= m_rocketTime) {
			m_rocketTime = 0.0f;
			Vector3 direction = ROCKET_DIRECTION;
			direction.Normalize();
			NewGO<Rocket>(0, ObjectName::ROCKET)->Init(m_center + ROCKET_START_OFFSET, direction, 0);
			m_isRocketFlying = true;
		}
		else if (m_isRocketFlying && FindGO<Rocket>(ObjectName::ROCKET) == nullptr) {
			m_isRocketFlying = false;
			m_timedShots.resize(m_shotIndex + 1);
			for (float offset : EXPLOSION_SHOT_OFFSETS) {
				m_timedShots.push_back(m_elapsed + offset);
			}
		}
		if (m_shotIndex + 1 < static_cast<int>(m_timedShots.size()) && m_elapsed >= m_timedShots[m_shotIndex + 1]) {
			m_shotIndex++;
			wchar_t name[64];
			swprintf_s(name, L"%02d_%s.bmp", m_shotIndex, m_subject.c_str());
			SaveWindowImage(m_outputDir + name);
			if (m_shotIndex + 1 < static_cast<int>(m_views.size())) {
				g_camera3D->SetPosition(m_views[m_shotIndex + 1].first);
				g_camera3D->SetTarget(m_views[m_shotIndex + 1].second);
			}
			if (m_shotIndex + 1 >= static_cast<int>(m_timedShots.size()) && !m_isRocketFlying && m_rocketTime <= 0.0f) {
				PostQuitMessage(0);
			}
		}
		return;
	}
	m_model.Update();
	UpdateShield();
	m_fillLight->Update();

	if (m_startDelay > 0.0f) {
		m_startDelay -= deltaTime;
		if (m_startDelay <= 0.0f) {
			m_shotIndex = 0;
			BeginShot();
		}
		return;
	}
	if (m_shotIndex < 0 || m_shotIndex >= static_cast<int>(m_shots.size())) {
		return;
	}

	m_timer += deltaTime;
	const Shot& shot = m_shots[m_shotIndex];
	if (m_phase == 0 && m_timer >= shot.poseTime) {
		m_model.SetAnimationSpeed(0.0f);
		m_phase = 1;
		m_timer = 0.0f;
	}
	else if (m_phase == 1 && m_timer >= SETTLE_TIME) {
		wchar_t name[64];
		swprintf_s(name, L"%02d_%s.bmp", m_shotIndex, shot.label.c_str());
		SaveWindowImage(m_outputDir + name);
		m_shotIndex++;
		if (m_shotIndex >= static_cast<int>(m_shots.size())) {
			PostQuitMessage(0);
			return;
		}
		BeginShot();
	}
}

void CaptureScene::Render(RenderContext& rc)
{
	if (m_isTimed || m_isPath) {
		return;
	}
	m_model.Draw(rc);
	if (m_hasShield) {
		m_shield.Draw(rc);
	}
}

bool CaptureScene::SaveWindowImage(const std::wstring& path) const
{
	HWND hwnd = nullptr;
	EnumThreadWindows(GetCurrentThreadId(), FindThreadWindow, reinterpret_cast<LPARAM>(&hwnd));
	if (hwnd == nullptr) {
		return false;
	}
	RECT rect;
	GetClientRect(hwnd, &rect);
	int width = rect.right - rect.left;
	int height = rect.bottom - rect.top;
	if (width <= 0 || height <= 0) {
		return false;
	}
	HDC windowDc = GetDC(hwnd);
	HDC memoryDc = CreateCompatibleDC(windowDc);
	HBITMAP bitmap = CreateCompatibleBitmap(windowDc, width, height);
	HGDIOBJ old = SelectObject(memoryDc, bitmap);
	const UINT PW_CLIENT_FULL = 0x00000001 | 0x00000002;
	PrintWindow(hwnd, memoryDc, PW_CLIENT_FULL);
	SelectObject(memoryDc, old);

	BITMAPINFOHEADER info = {};
	info.biSize = sizeof(info);
	info.biWidth = width;
	info.biHeight = height;
	info.biPlanes = 1;
	info.biBitCount = 24;
	info.biCompression = BI_RGB;
	int stride = (width * 3 + 3) & ~3;
	info.biSizeImage = stride * height;
	std::vector<BYTE> pixels(info.biSizeImage);
	GetDIBits(memoryDc, bitmap, 0, height, pixels.data(), reinterpret_cast<BITMAPINFO*>(&info), DIB_RGB_COLORS);

	DeleteObject(bitmap);
	DeleteDC(memoryDc);
	ReleaseDC(hwnd, windowDc);

	BITMAPFILEHEADER file = {};
	file.bfType = 0x4D42;
	file.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);
	file.bfSize = file.bfOffBits + info.biSizeImage;
	std::ofstream stream(path, std::ios::binary);
	if (!stream) {
		return false;
	}
	stream.write(reinterpret_cast<const char*>(&file), sizeof(file));
	stream.write(reinterpret_cast<const char*>(&info), sizeof(info));
	stream.write(reinterpret_cast<const char*>(pixels.data()), pixels.size());
	return true;
}
