#include "stdafx.h"
#include "Title.h"
#include "Game.h"
#include "GameFlow.h"
#include "Stage.h"
#include "Fade.h"
#include "SoundList.h"
#include "MathUtil.h"
#include "ObjectNames.h"
#include "CaptureScene.h"
#include "DisplayFont.h"

namespace
{
	const float SCREEN_WIDTH = 1920.0f;
	const float SCREEN_HEIGHT = 1080.0f;
	const Vector4 TINT_COLOR = { 0.03f, 0.02f, 0.01f, 0.35f };
	const Vector4 VIGNETTE_COLOR = { 0.0f, 0.0f, 0.0f, 0.8f };
	const Vector4 GLOW_COLOR = { 0.0f, 0.0f, 0.0f, 0.55f };
	const Vector2 GLOW_SIZE = { 1700.0f, 700.0f };

	const Vector3 TITLE_POSITION = { -520.0f, 200.0f, 0.0f };
	const float TITLE_SCALE = 3.2f * DisplayFont::SCALE;
	const Vector4 TITLE_COLOR = { 0.95f, 0.78f, 0.45f, 1.0f };
	const float TITLE_DELAY = 0.8f;
	const float TITLE_FADE_TIME = 1.4f;
	const float TITLE_SHADOW_OFFSET = 3.0f;
	const Vector4 TITLE_SHADOW_COLOR = { 0.0f, 0.0f, 0.0f, 0.7f };

	const float START_X = -170.0f;
	const float START_Y = -120.0f;
	const float START_SCALE = 1.15f * DisplayFont::SCALE;
	const float START_DELAY = 2.0f;
	const float START_FADE_TIME = 0.5f;
	const Vector4 START_COLOR = { 1.0f, 0.85f, 0.4f, 1.0f };
	const float START_PULSE_SPEED = 5.0f;
	const float START_SINK_TIME = 0.9f;
	const float START_SINK_DEPTH = 150.0f;
	const float START_FADE_OUT_TIME = 0.9f;
	const Vector3 START_FADE_COLOR = { 0.11f, 0.08f, 0.045f };

	const float CAMERA_NEAR = 0.5f;
	const float CAMERA_FAR = 20000.0f;
	const float CAMERA_HEIGHT = 170.0f;
	const float CAMERA_SPEED = 110.0f;
	const float CAMERA_LOOK_AHEAD = 0.9f;
	const float CAMERA_LOOK_DOWN = 25.0f;
	const float CAMERA_SWAY = 6.0f;
	const float CAMERA_SWAY_SPEED = 0.35f;
	const float FLOOR_RAY_LENGTH = 3000.0f;
	const float LAMP_FALLBACK_DROP = 150.0f;
	const float LOOP_FADE_TIME = 1.2f;

	const float DUST_MIN_SIZE = 4.0f;
	const float DUST_MAX_SIZE = 14.0f;
	const float DUST_MIN_SPEED = 20.0f;
	const float DUST_MAX_SPEED = 70.0f;
	const float DUST_SWAY = 30.0f;
	const Vector4 DUST_COLOR = { 1.0f, 0.82f, 0.55f, 1.0f };

	const float INPUT_WAIT_TIME = 1.2f;

	float Random01()
	{
		return static_cast<float>(rand()) / RAND_MAX;
	}

	Vector4 WithAlpha(const Vector4& color, float alpha)
	{
		return { color.x, color.y, color.z, color.w * alpha };
	}

	Vector3 CatmullRom(const Vector3& p0, const Vector3& p1, const Vector3& p2, const Vector3& p3, float t)
	{
		float t2 = t * t;
		float t3 = t2 * t;
		return (p1 * 2.0f + (p2 - p0) * t + (p0 * 2.0f - p1 * 5.0f + p2 * 4.0f - p3) * t2 + (p1 * 3.0f - p0 - p2 * 3.0f + p3) * t3) * 0.5f;
	}
}

Title::Title()
{
}

Title::~Title()
{
	if (m_stage != nullptr) {
		DeleteGO(m_stage);
	}
}

bool Title::Start()
{
	if (CaptureScene::IsRequested() && FindGO<CaptureScene>("capture") == nullptr) {
		NewGO<CaptureScene>(0, "capture");
		if (CaptureScene::GetSubject() != L"title") {
			DeleteGO(this);
			return true;
		}
	}
	m_fade = Fade::Get();

	m_stage = NewGO<Stage>(0, ObjectName::STAGE);
	m_stage->Load(GameFlow::GetLevelPath(0));
	g_camera3D->SetNear(CAMERA_NEAR);
	g_camera3D->SetFar(CAMERA_FAR);
	g_camera3D->SetUp(Vector3::Up);
	InitCameraPath();
	UpdateCamera(0.0f);

	m_tint.Init("Assets/sprite/UI_White.DDS", SCREEN_WIDTH, SCREEN_HEIGHT);
	m_vignette.Init("Assets/sprite/UI_Vignette.DDS", SCREEN_WIDTH, SCREEN_HEIGHT);
	m_vignette.SetMulColor(VIGNETTE_COLOR);
	m_vignette.Update();
	m_glow.Init("Assets/sprite/UI_Shade.DDS", GLOW_SIZE.x, GLOW_SIZE.y);
	m_glow.SetPosition({ 0.0f, TITLE_POSITION.y - 60.0f, 0.0f });

	for (auto& dust : m_dusts) {
		InitDust(dust, true);
	}

	m_titleText.SetFontType(DisplayFont::TYPE);
	m_titleText.SetText(L"CAVERN AMBUSH");
	m_titleText.SetPosition({ DisplayFont::MeasureCenterX(L"CAVERN AMBUSH", TITLE_SCALE), TITLE_POSITION.y, 0.0f });
	m_titleText.SetScale(TITLE_SCALE);

	m_startText.SetFontType(DisplayFont::TYPE);
	m_startText.SetText(L"はじめる");
	m_startText.SetPosition({ START_X, START_Y, 0.0f });
	m_startText.SetShadowParam(true, 2.0f, { 0.0f, 0.0f, 0.0f, 0.6f });

	UpdateIntro();
	return true;
}

void Title::InitCameraPath()
{
	for (const Vector3& lamp : m_stage->GetLampPositions()) {
		Vector3 point = lamp;
		point.y -= LAMP_FALLBACK_DROP;
		Vector3 bottom = lamp;
		bottom.y -= FLOOR_RAY_LENGTH;
		Vector3 hitPos;
		if (PhysicsWorld::GetInstance()->RayTest(lamp, bottom, hitPos)) {
			point.y = hitPos.y + CAMERA_HEIGHT;
		}
		m_cameraPath.push_back(point);
	}
	std::reverse(m_cameraPath.begin(), m_cameraPath.end());
	if (m_cameraPath.empty()) {
		Vector3 start = m_stage->GetPlayerStartPosition();
		start.y += CAMERA_HEIGHT;
		m_cameraPath.push_back(start);
	}
}

Vector3 Title::GetPathPoint(float position) const
{
	int count = static_cast<int>(m_cameraPath.size());
	if (count == 1) {
		return m_cameraPath[0];
	}
	position = MathUtil::Clamp(position, 0.0f, static_cast<float>(count - 1));
	int index = min(static_cast<int>(position), count - 2);
	float t = position - static_cast<float>(index);
	const Vector3& p0 = m_cameraPath[max(index - 1, 0)];
	const Vector3& p1 = m_cameraPath[index];
	const Vector3& p2 = m_cameraPath[index + 1];
	const Vector3& p3 = m_cameraPath[min(index + 2, count - 1)];
	return CatmullRom(p0, p1, p2, p3, t);
}

void Title::UpdateCamera(float deltaTime)
{
	int count = static_cast<int>(m_cameraPath.size());
	float lastPosition = static_cast<float>(count - 1) - CAMERA_LOOK_AHEAD;
	if (count >= 2) {
		int index = min(static_cast<int>(m_pathPosition), count - 2);
		float segmentLength = max((m_cameraPath[index + 1] - m_cameraPath[index]).Length(), 1.0f);
		m_pathPosition += CAMERA_SPEED * deltaTime / segmentLength;
		if (!m_isLooping && m_pathPosition >= lastPosition - 0.5f && !m_isStarting) {
			m_isLooping = true;
		}
	}
	if (m_isLooping) {
		m_loopFade += deltaTime / LOOP_FADE_TIME;
		if (m_loopFade >= 1.0f) {
			m_loopFade = 1.0f;
			m_pathPosition = 0.0f;
			m_isLooping = false;
		}
	}
	else if (m_loopFade > 0.0f) {
		m_loopFade = max(0.0f, m_loopFade - deltaTime / LOOP_FADE_TIME);
	}

	float position = min(m_pathPosition, lastPosition);
	Vector3 eye = GetPathPoint(position);
	Vector3 target = GetPathPoint(position + CAMERA_LOOK_AHEAD);
	target.y -= CAMERA_LOOK_DOWN;
	eye.y += sinf(m_timer * CAMERA_SWAY_SPEED * Math::PI2) * CAMERA_SWAY;

	if (m_isStarting) {
		float sink = MathUtil::Clamp01(m_startTimer / START_SINK_TIME);
		float eased = sink * sink;
		eye.y -= START_SINK_DEPTH * eased;
		target.y -= START_SINK_DEPTH * eased * 1.6f;
	}

	g_camera3D->SetPosition(eye);
	g_camera3D->SetTarget(target);
	g_camera3D->SetUp(Vector3::Up);
}

void Title::InitDust(Dust& dust, bool isRandomHeight)
{
	dust.size = DUST_MIN_SIZE + Random01() * (DUST_MAX_SIZE - DUST_MIN_SIZE);
	dust.position.x = (Random01() - 0.5f) * SCREEN_WIDTH;
	dust.position.y = isRandomHeight ? (Random01() - 0.5f) * SCREEN_HEIGHT : -SCREEN_HEIGHT * 0.5f - dust.size;
	dust.velocity.x = (Random01() - 0.3f) * DUST_MIN_SPEED;
	dust.velocity.y = DUST_MIN_SPEED + Random01() * (DUST_MAX_SPEED - DUST_MIN_SPEED);
	dust.alpha = 0.15f + Random01() * 0.45f;
	dust.phase = Random01() * Math::PI2;
	dust.sprite.Init("Assets/sprite/UI_Dot.DDS", dust.size, dust.size);
}

void Title::UpdateDust(float deltaTime)
{
	for (auto& dust : m_dusts) {
		dust.phase += deltaTime;
		dust.position += dust.velocity * deltaTime;
		dust.position.x += sinf(dust.phase * 1.3f) * DUST_SWAY * deltaTime;
		if (dust.position.y > SCREEN_HEIGHT * 0.5f + dust.size) {
			InitDust(dust, false);
		}
		dust.sprite.SetPosition(dust.position);
		dust.sprite.SetMulColor(WithAlpha(DUST_COLOR, dust.alpha * (0.7f + 0.3f * sinf(dust.phase * 2.0f))));
		dust.sprite.Update();
	}
}

void Title::UpdateIntro()
{
	float titleRate = MathUtil::SmoothStep(MathUtil::Clamp01((m_timer - TITLE_DELAY) / TITLE_FADE_TIME));
	m_titleText.SetColor(WithAlpha(TITLE_COLOR, titleRate));
	m_titleText.SetShadowParam(true, TITLE_SHADOW_OFFSET, WithAlpha(TITLE_SHADOW_COLOR, titleRate * titleRate));

	m_glow.SetMulColor(WithAlpha(GLOW_COLOR, titleRate));
	m_glow.Update();

	float tint = TINT_COLOR.w + (1.0f - TINT_COLOR.w) * MathUtil::SmoothStep(m_loopFade);
	m_tint.SetMulColor({ TINT_COLOR.x, TINT_COLOR.y, TINT_COLOR.z, tint });
	m_tint.Update();
}

void Title::UpdateStart()
{
	float startRate = MathUtil::Clamp01((m_timer - START_DELAY) / START_FADE_TIME);
	float pulse = 0.5f + 0.5f * sinf(m_timer * START_PULSE_SPEED);
	float scale = START_SCALE + pulse * 0.04f * DisplayFont::SCALE;
	if (m_isStarting) {
		scale += 0.25f * DisplayFont::SCALE * expf(-m_startTimer * 8.0f);
	}
	m_startText.SetScale(scale);
	m_startText.SetColor(WithAlpha(START_COLOR, startRate));

	if (m_isStarting || m_timer < INPUT_WAIT_TIME || m_fade->IsFading()) {
		return;
	}
	if (g_pad[0]->IsTrigger(enButtonA) || g_pad[0]->IsTrigger(enButtonStart)) {
		SoundList::Play(SoundId::MenuDecide, SoundList::MENU_VOLUME);
		SoundList::Play(SoundId::PlayerDive, 0.8f);
		m_isStarting = true;
		m_fade->StartFadeOut(START_FADE_OUT_TIME, START_FADE_COLOR);
	}
}

void Title::Update()
{
	float deltaTime = g_gameTime->GetFrameDeltaTime();
	m_timer += deltaTime;
	if (m_isStarting) {
		m_startTimer += deltaTime;
	}
	UpdateCamera(deltaTime);
	UpdateDust(deltaTime);
	UpdateIntro();
	UpdateStart();

	if (m_isStarting && m_fade->IsBlack()) {
		GameFlow::Get()->StartNewGame();
		NewGO<Game>(0, ObjectName::GAME);
		m_fade->StartFadeIn(1.0f);
		DeleteGO(this);
	}
}

void Title::Render(RenderContext& rc)
{
	m_tint.Draw(rc);
	m_vignette.Draw(rc);
	for (auto& dust : m_dusts) {
		dust.sprite.Draw(rc);
	}
	m_glow.Draw(rc);
	m_titleText.Draw(rc);
	m_startText.Draw(rc);
}
