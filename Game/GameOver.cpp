#include "stdafx.h"
#include "GameOver.h"
#include "Game.h"
#include "GameFlow.h"
#include "Title.h"
#include "Fade.h"
#include "SoundList.h"
#include "MathUtil.h"
#include "ObjectNames.h"
#include "DisplayFont.h"

namespace
{
	const float SCREEN_WIDTH = 1920.0f;
	const float SCREEN_HEIGHT = 1080.0f;
	const Vector4 GRADE_COLOR = { 0.10f, 0.02f, 0.015f, 0.68f };
	const float GRADE_TIME = 1.2f;
	const Vector4 FLASH_COLOR = { 0.85f, 0.08f, 0.05f, 0.55f };
	const float FLASH_TIME = 0.5f;
	const Vector4 VIGNETTE_COLOR = { 0.0f, 0.0f, 0.0f, 0.85f };
	const float INTRO_DELAY = 0.7f;
	const float CAMERA_ROLL = 7.0f;
	const float CAMERA_SINK = 25.0f;
	const float CAMERA_SETTLE_TIME = 3.5f;
	const float PUSH_IN_RATE = 0.06f;
	const float LOOK_DISTANCE = 100.0f;

	const float TITLE_Y = 370.0f;
	const float TITLE_SCALE = 2.8f * DisplayFont::SCALE;
	const float TITLE_POP_SCALE = 1.6f;
	const float TITLE_HALF_HEIGHT = 60.0f;
	const float TITLE_TIME = 0.35f;
	const Vector4 TITLE_COLOR = { 0.95f, 0.22f, 0.18f, 1.0f };
	const Vector3 TITLE_LINE_POSITION = { 0.0f, 215.0f, 0.0f };
	const Vector2 TITLE_LINE_SIZE = { 900.0f, 4.0f };
	const float TITLE_LINE_START = 0.2f;
	const float TITLE_LINE_TIME = 0.5f;

	const float STAGE_Y = 180.0f;
	const float STAGE_SCALE = 0.75f * DisplayFont::SCALE;
	const float STAGE_START = 0.35f;
	const Vector4 STAGE_COLOR = { 0.85f, 0.75f, 0.6f, 1.0f };

	const float MENU_START = 1.1f;
	const float MENU_FADE_TIME = 0.3f;
	const float MENU_PULSE_PERIOD = 1.6f;
	const Vector3 BUTTON_POSITION = { 700.0f, -492.0f, 0.0f };
	const float BUTTON_SIZE = 56.0f;
	const Vector2 PROMPT_POSITION = { 740.0f, -476.0f };
	const float PROMPT_SCALE = 0.7f * DisplayFont::SCALE;
	const Vector4 PROMPT_COLOR = { 0.9f, 0.85f, 0.75f, 1.0f };
	const float SELECT_POP_DECAY = 10.0f;

	const float TIP_LABEL_Y = -40.0f;
	const float TIP_TEXT_Y = -95.0f;
	const float TIP_LABEL_SCALE = 0.7f * DisplayFont::SCALE;
	const float TIP_TEXT_SCALE = 0.75f * DisplayFont::SCALE;
	const float TIP_START = 0.7f;
	const Vector4 TIP_LABEL_COLOR = { 1.0f, 0.75f, 0.35f, 1.0f };
	const Vector4 TIP_TEXT_COLOR = { 0.9f, 0.86f, 0.8f, 1.0f };

	const float INPUT_WAIT_TIME = 1.3f;
	const float TITLE_FADE_TIME = 0.8f;
	const Vector3 EXIT_FADE_COLOR = { 0.05f, 0.035f, 0.02f };
	const wchar_t* const MENU_LABEL = L"タイトルへ";
	const wchar_t* const TIP_LABEL = L"TOPIC";

	const float DUST_MIN_SPEED = 25.0f;
	const float DUST_MAX_SPEED = 70.0f;
	const Vector4 DUST_COLOR = { 0.9f, 0.62f, 0.45f, 1.0f };

	const wchar_t* const COMMON_TIPS[] = {
		L"潜っている間は、敵の弾が当たらない。危ないと思ったら、すぐに潜ろう。",
		L"弾は、潜っている間に自動でリロードされる。",
		L"潜ったまま正面から近づくと、気づかれる。横や後ろから回り込もう。",
		L"LB・RBでリーン。物陰から体を少しだけ出して撃てる。",
	};
	const wchar_t* const STAGE1_TIPS[] = {
		L"ランタンの光は、奥へ続く道しるべ。",
		L"門の横の木箱の陰に、潜ったときだけ通れる抜け道がある。",
	};
	const wchar_t* const STAGE2_TIPS[] = {
		L"盾持ち兵は、正面からの弾を防ぐ。潜って背後に回り込もう。",
		L"隊長は物陰に隠れる。顔を出した瞬間を狙おう。",
	};
	const wchar_t* const BOSS_TIPS[] = {
		L"ボスが手榴弾を投げてきたら、潜ってやり過ごそう。",
		L"物陰に隠れながら、下から狙い撃とう。",
	};

	template <size_t N>
	int ArrayCount(const wchar_t* const (&)[N])
	{
		return static_cast<int>(N);
	}

	const wchar_t* ChooseTip(int stage, bool isBoss)
	{
		const wchar_t* const* stageTips = STAGE1_TIPS;
		int stageCount = ArrayCount(STAGE1_TIPS);
		if (isBoss) {
			stageTips = BOSS_TIPS;
			stageCount = ArrayCount(BOSS_TIPS);
		}
		else if (stage == 1) {
			stageTips = STAGE2_TIPS;
			stageCount = ArrayCount(STAGE2_TIPS);
		}
		int commonCount = ArrayCount(COMMON_TIPS);
		int index = rand() % (stageCount * 2 + commonCount);
		if (index < stageCount * 2) {
			return stageTips[index % stageCount];
		}
		return COMMON_TIPS[index - stageCount * 2];
	}

	float Random01()
	{
		return static_cast<float>(rand()) / RAND_MAX;
	}

	Vector4 WithAlpha(const Vector4& color, float alpha)
	{
		return { color.x, color.y, color.z, color.w * alpha };
	}

	Vector4 Premul(const Vector4& color, float alpha)
	{
		float a = color.w * alpha;
		return { color.x * a, color.y * a, color.z * a, a };
	}

	float EaseOutCubic(float t)
	{
		float inv = 1.0f - t;
		return 1.0f - inv * inv * inv;
	}

}

GameOver::GameOver()
{
}

GameOver::~GameOver()
{
}

bool GameOver::Start()
{
	m_fade = Fade::Get();
	GameFlow* flow = GameFlow::Get();
	int stage = flow->GetCurrentStage();
	bool isBoss = flow->IsBossStage(stage);
	InitCamera();

	m_flash.Init("Assets/sprite/UI_White.DDS", SCREEN_WIDTH, SCREEN_HEIGHT);
	m_grade.Init("Assets/sprite/UI_White.DDS", SCREEN_WIDTH, SCREEN_HEIGHT);
	m_vignette.Init("Assets/sprite/UI_Vignette.DDS", SCREEN_WIDTH, SCREEN_HEIGHT);
	m_titleLine.Init("Assets/sprite/UI_White.DDS", TITLE_LINE_SIZE.x, TITLE_LINE_SIZE.y);
	m_titleLine.SetPosition(TITLE_LINE_POSITION);
	m_buttonA.Init("Assets/sprite/UI_ButtonA.DDS", BUTTON_SIZE, BUTTON_SIZE);
	m_buttonA.SetPosition(BUTTON_POSITION);
	UpdateOverlay();

	m_titleText.SetFontType(DisplayFont::TYPE);
	m_titleText.SetText(L"GAME OVER");

	wchar_t stageText[64];
	swprintf_s(stageText, L"%s  %s", GameFlow::GetStageLabel(stage), GameFlow::GetStageName(stage));
	m_stageText.SetFontType(DisplayFont::TYPE);
	m_stageText.SetText(stageText);
	m_stageText.SetScale(STAGE_SCALE);
	m_stageText.SetPosition({ DisplayFont::MeasureCenterX(stageText, STAGE_SCALE), STAGE_Y, 0.0f });

	const wchar_t* tip = ChooseTip(stage, isBoss);
	m_tipLabel.SetFontType(DisplayFont::TYPE);
	m_tipLabel.SetText(TIP_LABEL);
	m_tipLabel.SetScale(TIP_LABEL_SCALE);
	m_tipLabel.SetPosition({ DisplayFont::MeasureCenterX(TIP_LABEL, TIP_LABEL_SCALE), TIP_LABEL_Y, 0.0f });
	m_tipText.SetFontType(DisplayFont::TYPE);
	m_tipText.SetText(tip);
	m_tipText.SetScale(TIP_TEXT_SCALE);
	m_tipText.SetPosition({ DisplayFont::MeasureCenterX(tip, TIP_TEXT_SCALE), TIP_TEXT_Y, 0.0f });

	m_menuText.SetFontType(DisplayFont::TYPE);
	m_menuText.SetText(MENU_LABEL);
	m_menuText.SetScale(PROMPT_SCALE);
	m_menuText.SetPosition({ PROMPT_POSITION.x, PROMPT_POSITION.y, 0.0f });

	for (auto& dust : m_dusts) {
		InitDust(dust, true);
	}
	SoundList::Play(SoundId::EnemyDown, 0.9f);
	return true;
}

void GameOver::InitDust(Dust& dust, bool isRandomHeight)
{
	dust.size = 3.0f + Random01() * 8.0f;
	dust.position.x = (Random01() - 0.5f) * SCREEN_WIDTH;
	dust.position.y = isRandomHeight ? (Random01() - 0.5f) * SCREEN_HEIGHT : SCREEN_HEIGHT * 0.5f + dust.size;
	dust.speed = DUST_MIN_SPEED + Random01() * (DUST_MAX_SPEED - DUST_MIN_SPEED);
	dust.alpha = 0.08f + Random01() * 0.3f;
	dust.phase = Random01() * Math::PI2;
	dust.sprite.Init("Assets/sprite/UI_Dot.DDS", dust.size, dust.size);
}

void GameOver::UpdateDust(float deltaTime)
{
	float rate = MathUtil::Clamp01((m_timer - INTRO_DELAY) / 0.6f);
	for (auto& dust : m_dusts) {
		dust.phase += deltaTime;
		dust.position.y -= dust.speed * deltaTime;
		dust.position.x += sinf(dust.phase * 1.1f) * 20.0f * deltaTime;
		if (dust.position.y < -SCREEN_HEIGHT * 0.5f - dust.size) {
			InitDust(dust, false);
		}
		dust.sprite.SetPosition(dust.position);
		dust.sprite.SetMulColor(WithAlpha(DUST_COLOR, dust.alpha * rate));
		dust.sprite.Update();
	}
}

void GameOver::InitCamera()
{
	m_cameraPosition = g_camera3D->GetPosition();
	m_cameraForward = g_camera3D->GetForward();
	m_baseViewAngle = g_camera3D->GetViewAngle();
}

void GameOver::UpdateCamera()
{
	float rate = EaseOutCubic(MathUtil::Clamp01(m_timer / CAMERA_SETTLE_TIME));
	Vector3 position = m_cameraPosition;
	position.y -= CAMERA_SINK * rate;
	Vector3 up = Vector3::Up;
	Quaternion roll;
	roll.SetRotation(m_cameraForward, Math::DegToRad(CAMERA_ROLL * rate));
	roll.Apply(up);
	g_camera3D->SetPosition(position);
	g_camera3D->SetTarget(position + m_cameraForward * LOOK_DISTANCE);
	g_camera3D->SetUp(up);
	g_camera3D->SetViewAngle(m_baseViewAngle * (1.0f - PUSH_IN_RATE * rate));
}

void GameOver::UpdateOverlay()
{
	float flashRate = 1.0f - MathUtil::Clamp01(m_timer / FLASH_TIME);
	m_flash.SetMulColor(WithAlpha(FLASH_COLOR, flashRate * flashRate));
	m_flash.Update();
	float gradeRate = EaseOutCubic(MathUtil::Clamp01(m_timer / GRADE_TIME));
	m_grade.SetMulColor(WithAlpha(GRADE_COLOR, gradeRate));
	m_grade.Update();
	m_vignette.SetMulColor(WithAlpha(VIGNETTE_COLOR, gradeRate));
	m_vignette.Update();
}

void GameOver::UpdateIntro()
{
	float time = m_timer - INTRO_DELAY;
	float rate = MathUtil::Clamp01(time / TITLE_TIME);
	float scale = TITLE_SCALE * (1.0f + (TITLE_POP_SCALE - 1.0f) * (1.0f - EaseOutCubic(rate)));
	float halfWidth = DisplayFont::MeasureWidth(L"GAME OVER", scale) * 0.5f;
	float halfHeight = TITLE_HALF_HEIGHT * scale;
	m_titleText.SetScale(scale);
	m_titleText.SetPosition({ -halfWidth, TITLE_Y + halfHeight - TITLE_HALF_HEIGHT * TITLE_SCALE, 0.0f });
	m_titleText.SetColor(Premul(TITLE_COLOR, rate));
	m_titleText.SetShadowParam(true, 3.0f, { 0.0f, 0.0f, 0.0f, 0.7f * rate * rate });

	float lineRate = EaseOutCubic(MathUtil::Clamp01((time - TITLE_LINE_START) / TITLE_LINE_TIME));
	m_titleLine.SetScale({ lineRate, 1.0f, 1.0f });
	m_titleLine.SetMulColor(WithAlpha(TITLE_COLOR, 0.7f * lineRate));
	m_titleLine.Update();

	float stageRate = MathUtil::Clamp01((time - STAGE_START) / 0.4f);
	m_stageText.SetColor(Premul(STAGE_COLOR, stageRate));
	m_stageText.SetShadowParam(true, 2.0f, { 0.0f, 0.0f, 0.0f, 0.6f * stageRate });
	float tipRate = MathUtil::Clamp01((time - TIP_START) / 0.5f);
	m_tipLabel.SetColor(Premul(TIP_LABEL_COLOR, tipRate));
	m_tipLabel.SetShadowParam(true, 2.0f, { 0.0f, 0.0f, 0.0f, 0.6f * tipRate });
	m_tipText.SetColor(Premul(TIP_TEXT_COLOR, tipRate));
	m_tipText.SetShadowParam(true, 2.0f, { 0.0f, 0.0f, 0.0f, 0.6f * tipRate });
}

void GameOver::UpdateMenu(float deltaTime)
{
	float time = m_timer - INTRO_DELAY - MENU_START;
	float appear = MathUtil::Clamp01(time / MENU_FADE_TIME);
	float pulse = 0.55f + 0.45f * (0.5f + 0.5f * sinf((time - MENU_FADE_TIME) * Math::PI2 / MENU_PULSE_PERIOD));
	float alpha = appear * (time >= MENU_FADE_TIME && !m_isDecided ? pulse : 1.0f);
	m_selectPop *= expf(-SELECT_POP_DECAY * deltaTime);
	float squash = 1.0f - 0.1f * m_selectPop;
	m_buttonA.SetScale({ squash, squash, 1.0f });
	m_buttonA.SetMulColor({ 1.0f, 1.0f, 1.0f, alpha });
	m_buttonA.Update();
	m_menuText.SetColor(Premul(PROMPT_COLOR, alpha));
	m_menuText.SetShadowParam(true, 2.0f, { 0.0f, 0.0f, 0.0f, 0.6f * alpha });
}

void GameOver::UpdateExit()
{
	if (!m_fade->IsBlack()) {
		return;
	}
	Game* game = FindGO<Game>(ObjectName::GAME);
	if (game != nullptr) {
		DeleteGO(game);
	}
	NewGO<Title>(0, ObjectName::TITLE);
	m_fade->StartFadeIn();
	DeleteGO(this);
}

void GameOver::Update()
{
	float deltaTime = min(g_gameTime->GetFrameDeltaTime(), 0.1f);
	m_timer += deltaTime;
	UpdateCamera();
	UpdateOverlay();
	UpdateDust(deltaTime);
	UpdateIntro();
	UpdateMenu(deltaTime);

	if (m_isDecided) {
		UpdateExit();
		return;
	}
	if (m_timer < INTRO_DELAY + INPUT_WAIT_TIME || m_fade->IsFading()) {
		return;
	}
	if (g_pad[0]->IsTrigger(enButtonA) || g_pad[0]->IsTrigger(enButtonStart)) {
		m_isDecided = true;
		m_selectPop = 1.0f;
		m_fade->StartFadeOut(TITLE_FADE_TIME, EXIT_FADE_COLOR);
		SoundList::Play(SoundId::MenuDecide, SoundList::MENU_VOLUME);
	}
}

void GameOver::Render(RenderContext& rc)
{
	m_grade.Draw(rc);
	m_flash.Draw(rc);
	for (auto& dust : m_dusts) {
		dust.sprite.Draw(rc);
	}
	m_vignette.Draw(rc);
	float time = m_timer - INTRO_DELAY;
	if (time <= 0.0f) {
		return;
	}
	m_titleLine.Draw(rc);
	m_titleText.Draw(rc);
	if (time > STAGE_START) {
		m_stageText.Draw(rc);
	}
	if (time > MENU_START) {
		m_buttonA.Draw(rc);
		m_menuText.Draw(rc);
	}
	if (time > TIP_START) {
		m_tipLabel.Draw(rc);
		m_tipText.Draw(rc);
	}
}

