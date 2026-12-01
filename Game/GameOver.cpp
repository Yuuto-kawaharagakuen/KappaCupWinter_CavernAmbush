#include "stdafx.h"
#include "GameOver.h"
#include "Game.h"
#include "GameFlow.h"
#include "Title.h"
#include "Fade.h"
#include "SoundList.h"
#include "MathUtil.h"
#include "ObjectNames.h"

namespace
{
	const float SCREEN_WIDTH = 1920.0f;
	const float SCREEN_HEIGHT = 1080.0f;
	const Vector4 BACKGROUND_COLOR = { 0.10f, 0.03f, 0.025f, 1.0f };
	const Vector4 VIGNETTE_COLOR = { 0.0f, 0.0f, 0.0f, 0.75f };
	const float LATIN_CHAR_WIDTH = 25.0f;
	const float JAPANESE_CHAR_WIDTH = 50.0f;

	const float TITLE_Y = 330.0f;
	const float TITLE_SCALE = 2.8f;
	const float TITLE_POP_SCALE = 1.6f;
	const float TITLE_TIME = 0.35f;
	const Vector4 TITLE_COLOR = { 0.95f, 0.22f, 0.18f, 1.0f };
	const Vector3 TITLE_LINE_POSITION = { 0.0f, 215.0f, 0.0f };
	const Vector2 TITLE_LINE_SIZE = { 900.0f, 4.0f };
	const float TITLE_LINE_START = 0.2f;
	const float TITLE_LINE_TIME = 0.5f;

	const float STAGE_Y = 180.0f;
	const float STAGE_SCALE = 0.75f;
	const float STAGE_START = 0.35f;
	const Vector4 STAGE_COLOR = { 0.85f, 0.75f, 0.6f, 1.0f };

	const float MENU_X = -110.0f;
	const float MENU_TOP_Y = 40.0f;
	const float MENU_SPACING = 90.0f;
	const float MENU_SCALE = 1.0f;
	const float MENU_SELECTED_SCALE = 1.15f;
	const float MENU_START = 0.45f;
	const float MENU_FADE_TIME = 0.3f;
	const float MENU_BAR_OFFSET_Y = -30.0f;
	const Vector2 MENU_BAR_SIZE = { 520.0f, 70.0f };
	const Vector4 MENU_BAR_COLOR = { 1.0f, 0.75f, 0.35f, 0.16f };
	const float MENU_BAR_SPEED = 18.0f;
	const Vector4 SELECTED_COLOR = { 1.0f, 0.85f, 0.4f, 1.0f };
	const Vector4 UNSELECTED_COLOR = { 0.55f, 0.5f, 0.5f, 1.0f };
	const float SELECT_POP_DECAY = 10.0f;

	const float TIP_LABEL_Y = -220.0f;
	const float TIP_TEXT_Y = -275.0f;
	const float TIP_LABEL_SCALE = 0.7f;
	const float TIP_TEXT_SCALE = 0.7f;
	const float TIP_START = 0.7f;
	const Vector4 TIP_LABEL_COLOR = { 1.0f, 0.75f, 0.35f, 1.0f };
	const Vector4 TIP_TEXT_COLOR = { 0.9f, 0.86f, 0.8f, 1.0f };

	const float INPUT_WAIT_TIME = 0.6f;
	const float STICK_THRESHOLD = 0.5f;
	const float STICK_RELEASE = 0.3f;
	const float RETRY_FADE_TIME = 0.45f;
	const float TITLE_FADE_TIME = 0.8f;
	const Vector3 RETRY_FADE_COLOR = { 0.05f, 0.035f, 0.02f };

	const float DUST_MIN_SPEED = 25.0f;
	const float DUST_MAX_SPEED = 70.0f;
	const Vector4 DUST_COLOR = { 0.9f, 0.62f, 0.45f, 1.0f };

	const wchar_t* const MENU_LABELS[] = {
		L"リトライ",
		L"タイトルへ",
	};

	const wchar_t* const COMMON_TIPS[] = {
		L"潜っている間は敵の弾が当たらない 危ないと思ったらすぐ潜ろう",
		L"弾は潜っている間にXでリロードできる",
		L"潜ったまま正面から近づくと気づかれる 横や後ろから回り込もう",
		L"LB RBでリーン 物陰から体を少しだけ出して撃てる",
	};
	const wchar_t* const STAGE1_TIPS[] = {
		L"ランタンの光は奥へ続く道しるべ",
		L"門の横の木箱の陰に 潜ったときだけ通れる抜け道がある",
	};
	const wchar_t* const STAGE2_TIPS[] = {
		L"盾持ち兵は正面の弾を防ぐ 潜って背後に回り込もう",
		L"隊長は物陰に隠れる 顔を出した瞬間を狙おう",
	};
	const wchar_t* const BOSS_TIPS[] = {
		L"ボスが手榴弾を投げてきたら潜ってやり過ごそう",
		L"物陰に隠れながら 下から狙い撃とう",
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

	float EaseOutCubic(float t)
	{
		float inv = 1.0f - t;
		return 1.0f - inv * inv * inv;
	}

	float CenterX(const wchar_t* text, float scale, float charWidth)
	{
		return -static_cast<float>(wcslen(text)) * charWidth * scale * 0.5f;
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
	m_canRetry = flow->CanRetry();
	if (!m_canRetry) {
		m_select = enMenu_Title;
	}
	int stage = flow->GetCurrentStage();
	bool isBoss = flow->IsBossStage(stage);

	m_background.Init("Assets/sprite/UI_White.DDS", SCREEN_WIDTH, SCREEN_HEIGHT);
	m_background.SetMulColor(BACKGROUND_COLOR);
	m_background.Update();
	m_vignette.Init("Assets/sprite/UI_Vignette.DDS", SCREEN_WIDTH, SCREEN_HEIGHT);
	m_vignette.SetMulColor(VIGNETTE_COLOR);
	m_vignette.Update();
	m_titleLine.Init("Assets/sprite/UI_White.DDS", TITLE_LINE_SIZE.x, TITLE_LINE_SIZE.y);
	m_titleLine.SetPosition(TITLE_LINE_POSITION);
	m_menuBar.Init("Assets/sprite/UI_White.DDS", MENU_BAR_SIZE.x, MENU_BAR_SIZE.y);

	m_titleText.SetText(L"GAME OVER");

	wchar_t stageText[64];
	if (isBoss) {
		swprintf_s(stageText, L"%s  %s  ここではリトライできない", GameFlow::GetStageLabel(stage), GameFlow::GetStageName(stage));
	}
	else {
		swprintf_s(stageText, L"%s  %s", GameFlow::GetStageLabel(stage), GameFlow::GetStageName(stage));
	}
	m_stageText.SetFontType(enFontType::Bold);
	m_stageText.SetText(stageText);
	m_stageText.SetScale(STAGE_SCALE);
	m_stageText.SetPosition({ CenterX(stageText, STAGE_SCALE, JAPANESE_CHAR_WIDTH * 0.8f), STAGE_Y, 0.0f });

	const wchar_t* tip = ChooseTip(stage, isBoss);
	m_tipLabel.SetFontType(enFontType::Bold);
	m_tipLabel.SetText(L"ヒント");
	m_tipLabel.SetScale(TIP_LABEL_SCALE);
	m_tipLabel.SetPosition({ CenterX(L"ヒント", TIP_LABEL_SCALE, JAPANESE_CHAR_WIDTH), TIP_LABEL_Y, 0.0f });
	m_tipText.SetFontType(enFontType::Bold);
	m_tipText.SetText(tip);
	m_tipText.SetScale(TIP_TEXT_SCALE);
	m_tipText.SetPosition({ CenterX(tip, TIP_TEXT_SCALE, JAPANESE_CHAR_WIDTH), TIP_TEXT_Y, 0.0f });

	for (int i = 0; i < enMenu_Num; i++) {
		m_menuText[i].SetFontType(enFontType::Bold);
		m_menuText[i].SetText(MENU_LABELS[i]);
		m_menuText[i].SetShadowParam(true, 2.0f, { 0.0f, 0.0f, 0.0f, 0.6f });
	}
	m_menuBarY = MENU_TOP_Y - MENU_SPACING * m_select + MENU_BAR_OFFSET_Y;

	for (auto& dust : m_dusts) {
		InitDust(dust, true);
	}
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
	for (auto& dust : m_dusts) {
		dust.phase += deltaTime;
		dust.position.y -= dust.speed * deltaTime;
		dust.position.x += sinf(dust.phase * 1.1f) * 20.0f * deltaTime;
		if (dust.position.y < -SCREEN_HEIGHT * 0.5f - dust.size) {
			InitDust(dust, false);
		}
		dust.sprite.SetPosition(dust.position);
		dust.sprite.SetMulColor(WithAlpha(DUST_COLOR, dust.alpha));
		dust.sprite.Update();
	}
}

void GameOver::UpdateIntro()
{
	float rate = MathUtil::Clamp01(m_timer / TITLE_TIME);
	float scale = TITLE_SCALE * (1.0f + (TITLE_POP_SCALE - 1.0f) * (1.0f - EaseOutCubic(rate)));
	float halfWidth = 9.0f * LATIN_CHAR_WIDTH * scale * 0.5f;
	float halfHeight = 20.0f * scale;
	m_titleText.SetScale(scale);
	m_titleText.SetPosition({ -halfWidth, TITLE_Y + halfHeight - 20.0f * TITLE_SCALE, 0.0f });
	m_titleText.SetColor(WithAlpha(TITLE_COLOR, rate));
	m_titleText.SetShadowParam(true, 3.0f, { 0.0f, 0.0f, 0.0f, 0.7f * rate * rate });

	float lineRate = EaseOutCubic(MathUtil::Clamp01((m_timer - TITLE_LINE_START) / TITLE_LINE_TIME));
	m_titleLine.SetScale({ lineRate, 1.0f, 1.0f });
	m_titleLine.SetMulColor(WithAlpha(TITLE_COLOR, 0.7f * lineRate));
	m_titleLine.Update();

	float stageRate = MathUtil::Clamp01((m_timer - STAGE_START) / 0.4f);
	m_stageText.SetColor(WithAlpha(STAGE_COLOR, stageRate));
	float tipRate = MathUtil::Clamp01((m_timer - TIP_START) / 0.5f);
	m_tipLabel.SetColor(WithAlpha(TIP_LABEL_COLOR, tipRate));
	m_tipText.SetColor(WithAlpha(TIP_TEXT_COLOR, tipRate));
}

void GameOver::UpdateMenu(float deltaTime)
{
	float menuRate = EaseOutCubic(MathUtil::Clamp01((m_timer - MENU_START) / MENU_FADE_TIME));
	m_selectPop *= expf(-SELECT_POP_DECAY * deltaTime);
	for (int i = 0; i < enMenu_Num; i++) {
		bool isSelected = i == m_select;
		bool isEnabled = i != enMenu_Retry || m_canRetry;
		float scale = isSelected ? MENU_SELECTED_SCALE + m_selectPop * 0.15f : MENU_SCALE;
		float x = MENU_X - (1.0f - menuRate) * 40.0f;
		m_menuText[i].SetPosition({ x, MENU_TOP_Y - MENU_SPACING * i, 0.0f });
		m_menuText[i].SetScale(scale);
		Vector4 color = isSelected ? SELECTED_COLOR : UNSELECTED_COLOR;
		m_menuText[i].SetColor(WithAlpha(color, menuRate * (isEnabled ? 1.0f : 0.0f)));
	}
	float targetY = MENU_TOP_Y - MENU_SPACING * m_select + MENU_BAR_OFFSET_Y;
	m_menuBarY = MathUtil::Damp(m_menuBarY, targetY, MENU_BAR_SPEED, deltaTime);
	m_menuBar.SetPosition({ 0.0f, m_menuBarY, 0.0f });
	m_menuBar.SetScale({ 0.8f + 0.2f * menuRate + m_selectPop * 0.05f, 1.0f, 1.0f });
	m_menuBar.SetMulColor(WithAlpha(MENU_BAR_COLOR, menuRate));
	m_menuBar.Update();
}

void GameOver::Update()
{
	float deltaTime = g_gameTime->GetFrameDeltaTime();
	m_timer += deltaTime;
	UpdateDust(deltaTime);
	UpdateIntro();
	UpdateMenu(deltaTime);

	if (m_isDecided) {
		if (m_fade->IsBlack()) {
			if (m_select == enMenu_Retry) {
				GameFlow::Get()->Retry();
				NewGO<Game>(0, ObjectName::GAME);
			}
			else {
				NewGO<Title>(0, ObjectName::TITLE);
			}
			m_fade->StartFadeIn();
			DeleteGO(this);
		}
		return;
	}

	if (m_timer < INPUT_WAIT_TIME || m_fade->IsFading()) {
		return;
	}

	UpdateSelect();
	if (g_pad[0]->IsTrigger(enButtonA) || g_pad[0]->IsTrigger(enButtonStart)) {
		m_isDecided = true;
		m_selectPop = 1.0f;
		bool isRetry = m_select == enMenu_Retry;
		m_fade->StartFadeOut(isRetry ? RETRY_FADE_TIME : TITLE_FADE_TIME, RETRY_FADE_COLOR);
		SoundList::Play(SoundId::MenuDecide, SoundList::MENU_VOLUME);
	}
}

void GameOver::UpdateSelect()
{
	if (!m_canRetry) {
		return;
	}
	int move = 0;
	if (g_pad[0]->IsTrigger(enButtonUp)) {
		move = -1;
	}
	if (g_pad[0]->IsTrigger(enButtonDown)) {
		move = 1;
	}

	float stickY = g_pad[0]->GetLStickYF();
	if (!m_isStickTilted && fabsf(stickY) >= STICK_THRESHOLD) {
		m_isStickTilted = true;
		move = stickY > 0.0f ? -1 : 1;
	}
	else if (fabsf(stickY) < STICK_RELEASE) {
		m_isStickTilted = false;
	}

	if (move == 0) {
		return;
	}
	m_select = (m_select + move + enMenu_Num) % enMenu_Num;
	m_selectPop = 1.0f;
	SoundList::Play(SoundId::MenuCursor, SoundList::MENU_VOLUME);
}

void GameOver::Render(RenderContext& rc)
{
	m_background.Draw(rc);
	for (auto& dust : m_dusts) {
		dust.sprite.Draw(rc);
	}
	m_vignette.Draw(rc);
	m_titleLine.Draw(rc);
	m_titleText.Draw(rc);
	m_stageText.Draw(rc);
	m_menuBar.Draw(rc);
	for (auto& menu : m_menuText) {
		menu.Draw(rc);
	}
	m_tipLabel.Draw(rc);
	m_tipText.Draw(rc);
}
