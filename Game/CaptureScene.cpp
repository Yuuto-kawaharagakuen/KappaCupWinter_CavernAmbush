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
#include <fstream>

namespace
{
	const wchar_t* const CAPTURE_ARG = L"-capture";
	const wchar_t* const SHIELD_MOUNT_BONE = L"ShieldMount";
	const char* const SHIELD_MODEL_PATH = "Assets/modelData/Prop_RiotShield.tkm";
	const char* const CLIP_NAMES[] = { "Idle", "Walk", "Shoot", "Death", "Look", "Aim", "AimWalk", "Run", "Back", "StrafeL", "StrafeR", "Hit", "AimIdle", "CrouchAim" };
	const float CAMERA_NEAR = 0.5f;
	const float CAMERA_FAR = 20000.0f;
	const float FLOOR_RAY_LENGTH = 3000.0f;
	const float SUBJECT_OFFSET = 180.0f;
	const float SETTLE_TIME = 0.4f;
	const Vector3 FILL_LIGHT_OFFSET = { 0.0f, 260.0f, 120.0f };
	const Vector3 FILL_LIGHT_COLOR = { 2.2f, 2.0f, 1.8f };
	const float FILL_LIGHT_RANGE = 700.0f;
	const float CLEAR_KILL_TIME = 6.0f;
	const float CLEAR_SHOT_OFFSETS[] = { 0.05f, 0.3f, 0.6f, 1.0f, 1.5f, 2.0f, 2.5f, 3.0f, 3.5f, 4.0f, 5.0f, 7.0f };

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
		if (IsWindowVisible(hwnd) && GetWindow(hwnd, GW_OWNER) == nullptr) {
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
	if (m_subject == L"fade") {
		m_isTimed = true;
		m_timedShots = { 2.0f };
		Fade::Get()->StartFadeOut(0.5f, { 0.11f, 0.08f, 0.045f }, L"移動中...");
		return true;
	}

	m_stage = NewGO<Stage>(0, ObjectName::STAGE);
	m_stage->Load(GameFlow::GetLevelPath(0));
	g_camera3D->SetNear(CAMERA_NEAR);
	g_camera3D->SetFar(CAMERA_FAR);
	g_camera3D->SetUp(Vector3::Up);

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

void CaptureScene::InitSubject()
{
	bool isShield = m_subject == L"shield";
	std::string prefix = isShield ? "SwatShield_" : "Swat_";
	for (int i = 0; i < enClip_Num; i++) {
		std::string name = CLIP_NAMES[i];
		if (isShield && i > enClip_AimWalk) {
			name = i <= enClip_StrafeR ? "AimWalk" : "Aim";
		}
		std::string path = "Assets/animData/" + prefix + name + ".tka";
		m_clips[i].Load(path.c_str());
		m_clips[i].SetLoopFlag(i != enClip_Shoot && i != enClip_Death && i != enClip_Hit);
	}
	m_model.Init(isShield ? "Assets/modelData/SwatShield.tkm" : "Assets/modelData/SwatSoldier.tkm", m_clips, enClip_Num);
	float scale = m_subject == L"captain" ? 1.12f : 1.0f;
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
		if (m_shotIndex + 1 < static_cast<int>(m_timedShots.size()) && m_elapsed >= m_timedShots[m_shotIndex + 1]) {
			m_shotIndex++;
			wchar_t name[64];
			swprintf_s(name, L"%02d_%s.bmp", m_shotIndex, m_subject.c_str());
			SaveWindowImage(m_outputDir + name);
			if (m_shotIndex + 1 >= static_cast<int>(m_timedShots.size())) {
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
	if (m_isTimed) {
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
