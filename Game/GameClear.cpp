#include "stdafx.h"
#include "GameClear.h"
#include "GameFlow.h"
#include "Game.h"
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
	const float MAX_DELTA_TIME = 0.05f;

	const float FLASH_TIME = 0.18f;
	const float FLASH_ALPHA = 0.8f;
	const float GRADE_START = 0.15f;
	const float GRADE_TIME = 0.8f;
	const float GRADE_ALPHA = 0.4f;
	const float GRADE_BREATH_ALPHA = 0.08f;
	const Vector4 GRADE_COLOR = { 0.10f, 0.07f, 0.04f, 1.0f };
	const float BAR_START = 0.2f;
	const float BAR_TIME = 0.5f;
	const float BAR_HEIGHT = 96.0f;
	const Vector4 BAR_COLOR = { 0.02f, 0.015f, 0.01f, 1.0f };
	const float BAND_START = 0.9f;
	const float BAND_TIME = 0.4f;
	const Vector2 BAND_SIZE = { 900.0f, 1080.0f };
	const Vector4 BAND_COLOR = { 0.05f, 0.035f, 0.025f, 0.75f };

	const float LEFT_X = -800.0f;
	const float TITLE_START = 1.1f;
	const float TITLE_TIME = 0.35f;
	const float TITLE_SLIDE = 24.0f;
	const Vector2 TITLE_POSITION = { LEFT_X, 372.0f };
	const float TITLE_SCALE = 1.8f * DisplayFont::SCALE;
	const Vector4 TITLE_COLOR = { 0.96f, 0.90f, 0.78f, 1.0f };
	const float SUBTITLE_DELAY = 0.1f;
	const Vector2 SUBTITLE_POSITION = { LEFT_X, 262.0f };
	const float SUBTITLE_SCALE = 0.8f * DisplayFont::SCALE;
	const Vector4 SUBTITLE_COLOR = { 0.85f, 0.75f, 0.60f, 0.85f };
	const Vector2 RULE_POSITION = { LEFT_X, 205.0f };
	const Vector2 RULE_SIZE = { 560.0f, 3.0f };
	const Vector4 RULE_COLOR = { 1.0f, 0.78f, 0.38f, 0.9f };

	const float TIME_LABEL_START = 1.7f;
	const Vector2 TIME_LABEL_POSITION = { LEFT_X, 170.0f };
	const float LABEL_SCALE = 0.6f * DisplayFont::SCALE;
	const Vector4 LABEL_COLOR = { 0.85f, 0.75f, 0.60f, 0.8f };
	const float COUNT_START = 1.85f;
	const float COUNT_TIME = 1.0f;
	const float LOCK_TIME = COUNT_START + COUNT_TIME;
	const float LOCK_POP_TIME = 0.12f;
	const Vector2 TIME_POSITION = { LEFT_X, 140.0f };
	const float TIME_SCALE = 2.2f * DisplayFont::SCALE;
	const float DIGIT_WIDTH = 57.0f;
	const float SEPARATOR_WIDTH = 30.0f;
	const Vector4 TIME_COLOR = { 1.0f, 0.97f, 0.90f, 1.0f };
	const float TICK_INTERVAL = 0.05f;
	const float TICK_VOLUME = 0.2f;

	const Vector2 RANK_LABEL_POSITION = { LEFT_X, 0.0f };
	const float STAMP_START = 3.65f;
	const float STAMP_FALL_TIME = 0.14f;
	const float CONTACT_TIME = STAMP_START + STAMP_FALL_TIME;
	const float STAMP_SETTLE_TIME = 0.18f;
	const float STAMP_FALL_SCALE = 2.6f;
	const float STAMP_CONTACT_SCALE = 0.92f;
	const float HIT_STOP_TIME = 0.06f;
	const Vector3 STAMP_CENTER = { -640.0f, -185.0f, 0.0f };
	const float SPLAT_SIZE = 390.0f;
	const float SPLAT_ANGLE = -12.0f;
	const float RING_SIZE = 280.0f;
	const float LETTER_SIZE = 205.0f;
	const float STAMP_ANGLE = -8.0f;
	const float GLOW_SIZE = 500.0f;
	const float SHAKE_AMOUNT = 10.0f;
	const float SHAKE_AMOUNT_SMALL = 4.0f;
	const float SHAKE_DECAY = 12.0f;

	const float COMMENT_START = 4.5f;
	const float COMMENT_CHAR_TIME = 0.035f;
	const Vector2 COMMENT_POSITION = { -460.0f, -165.0f };
	const float COMMENT_SCALE = 1.0f * DisplayFont::SCALE;

	const float PROMPT_START = 5.4f;
	const float INPUT_START = 5.7f;
	const float SKIP_GUARD_TIME = 0.3f;
	const Vector3 BUTTON_POSITION = { 700.0f, -492.0f, 0.0f };
	const float BUTTON_SIZE = 56.0f;
	const Vector2 PROMPT_POSITION = { 740.0f, -476.0f };
	const float PROMPT_SCALE = 0.7f * DisplayFont::SCALE;
	const Vector4 PROMPT_COLOR = { 0.9f, 0.85f, 0.75f, 1.0f };

	const float EXIT_UI_FADE_TIME = 0.25f;
	const float EXIT_BAR_TIME = 0.5f;
	const float EXIT_FADE_IN_TIME = 0.8f;

	const float PUSH_IN_TIME = 8.0f;
	const float PUSH_IN_RATE = 0.04f;
	const float DRIFT_ANGLE = 0.3f;
	const float DRIFT_PERIOD = 8.0f;
	const float START_KICK_ANGLE = 1.5f;
	const float STAMP_KICK_ANGLE = -1.2f;
	const float FOCUS_FALLBACK_DISTANCE = 500.0f;

	const float SPARK_DISTANCE = 260.0f;
	const float SPARK_TIME = 0.5f;
	const float DUST_SPEED = 12.0f;
	const Vector4 DUST_COLOR = { 1.0f, 0.82f, 0.55f, 1.0f };
	const int SECONDS_PER_MINUTE = 60;

	struct RankRule
	{
		const char* texture;
		float maxTime;
		Vector4 color;
		const wchar_t* comment;
	};
	const RankRule RANK_RULES[] = {
		{ "Assets/sprite/UI_Rank_S.DDS", 300.0f, { 1.0f, 0.80f, 0.35f, 1.0f }, L"完璧な狩りだった" },
		{ "Assets/sprite/UI_Rank_A.DDS", 600.0f, { 0.86f, 0.28f, 0.18f, 1.0f }, L"見事な狩りだった" },
		{ "Assets/sprite/UI_Rank_B.DDS", 900.0f, { 0.70f, 0.62f, 0.50f, 1.0f }, L"任務完了" },
		{ "Assets/sprite/UI_Rank_C.DDS", FLT_MAX, { 0.55f, 0.55f, 0.55f, 1.0f }, L"次はもっと鮮やかに" },
	};
	const float RANK_GLOW_RATES[] = { 1.0f, 0.7f, 0.4f, 0.0f };

	float Random01()
	{
		return static_cast<float>(rand()) / RAND_MAX;
	}

	float Rate(float timer, float start, float duration)
	{
		return MathUtil::Clamp01((timer - start) / duration);
	}

	float EaseOutCubic(float t)
	{
		float inv = 1.0f - t;
		return 1.0f - inv * inv * inv;
	}

	float EaseOutQuad(float t)
	{
		return 1.0f - (1.0f - t) * (1.0f - t);
	}

	float EaseOutExpo(float t)
	{
		return t >= 1.0f ? 1.0f : 1.0f - powf(2.0f, -10.0f * t);
	}

	float EaseOutQuart(float t)
	{
		float inv = 1.0f - t;
		return 1.0f - inv * inv * inv * inv;
	}

	float EaseInOutSine(float t)
	{
		return 0.5f - 0.5f * cosf(t * Math::PI);
	}

	Vector4 Premultiply(const Vector4& color, float alpha)
	{
		float a = color.w * alpha;
		return { color.x * a, color.y * a, color.z * a, a };
	}

	Vector4 WithAlpha(const Vector4& color, float alpha)
	{
		return { color.x, color.y, color.z, color.w * alpha };
	}

	Quaternion RotationZ(float degree)
	{
		Quaternion rotation;
		rotation.SetRotationDegZ(degree);
		return rotation;
	}
}

GameClear::GameClear()
{
}

GameClear::~GameClear()
{
	if (m_baseViewAngle > 0.0f && g_graphicsEngine != nullptr) {
		g_camera3D->SetViewAngle(m_baseViewAngle);
	}
}

bool GameClear::Start()
{
	m_fade = Fade::Get();
	m_totalTime = GameFlow::Get()->GetTotalTime();
	InitCamera();

	m_flash.Init("Assets/sprite/UI_White.DDS", SCREEN_WIDTH, SCREEN_HEIGHT);
	m_grade.Init("Assets/sprite/UI_White.DDS", SCREEN_WIDTH, SCREEN_HEIGHT);
	m_barTop.Init("Assets/sprite/UI_White.DDS", SCREEN_WIDTH, 1.0f);
	m_barBottom.Init("Assets/sprite/UI_White.DDS", SCREEN_WIDTH, 1.0f);
	m_band.Init("Assets/sprite/UI_GradLeft.DDS", BAND_SIZE.x, BAND_SIZE.y);
	m_band.SetPosition({ -SCREEN_WIDTH * 0.5f + BAND_SIZE.x * 0.5f, 0.0f, 0.0f });
	m_titleRule.Init("Assets/sprite/UI_White.DDS", RULE_SIZE.x, RULE_SIZE.y);
	m_titleRule.SetPivot({ 0.0f, 0.5f });

	const RankRule* rank = &RANK_RULES[0];
	for (int i = 0; i < static_cast<int>(sizeof(RANK_RULES) / sizeof(RANK_RULES[0])); i++) {
		if (m_totalTime <= RANK_RULES[i].maxTime) {
			rank = &RANK_RULES[i];
			m_rankLevel = i;
			break;
		}
	}
	m_rankColor = rank->color;
	m_comment = rank->comment;
	m_inkSplat.Init("Assets/sprite/UI_InkSplat.DDS", SPLAT_SIZE, SPLAT_SIZE);
	m_stampRing.Init("Assets/sprite/UI_StampRing.DDS", RING_SIZE, RING_SIZE);
	m_rankLetter.Init(rank->texture, LETTER_SIZE, LETTER_SIZE);
	m_rankFlash.Init(rank->texture, LETTER_SIZE, LETTER_SIZE, AlphaBlendMode_Add);
	m_rankGlow.Init("Assets/sprite/UI_Shade.DDS", GLOW_SIZE, GLOW_SIZE);
	m_buttonA.Init("Assets/sprite/UI_ButtonA.DDS", BUTTON_SIZE, BUTTON_SIZE);
	m_buttonA.SetPosition(BUTTON_POSITION);

	m_titleText.SetFontType(DisplayFont::TYPE);
	m_titleText.SetText(L"GAME CLEAR");
	m_titleText.SetScale(TITLE_SCALE);
	m_subtitleText.SetFontType(DisplayFont::TYPE);
	m_subtitleText.SetText(L"賊の頭目を討伐した");
	m_subtitleText.SetScale(SUBTITLE_SCALE);
	m_timeLabel.SetFontType(DisplayFont::TYPE);
	m_timeLabel.SetText(L"CLEAR TIME");
	m_timeLabel.SetScale(LABEL_SCALE);
	m_rankLabel.SetFontType(DisplayFont::TYPE);
	m_rankLabel.SetText(L"RANK");
	m_rankLabel.SetScale(LABEL_SCALE);
	for (auto& digit : m_timeDigits) {
		digit.SetFontType(DisplayFont::TYPE);
		digit.SetScale(TIME_SCALE);
	}
	SetTimeText(0.0f);
	m_commentText.SetFontType(DisplayFont::TYPE);
	m_commentText.SetScale(COMMENT_SCALE);
	m_promptText.SetFontType(DisplayFont::TYPE);
	m_promptText.SetText(L"タイトルへ");
	m_promptText.SetScale(PROMPT_SCALE);
	m_promptText.SetPosition({ PROMPT_POSITION.x, PROMPT_POSITION.y, 0.0f });

	for (auto& spark : m_sparks) {
		spark.sprite.Init("Assets/sprite/UI_Spark.DDS", 64.0f, 16.0f);
	}
	for (auto& dust : m_dusts) {
		dust.size = 4.0f + Random01() * 5.0f;
		dust.position = { (Random01() - 0.5f) * SCREEN_WIDTH, (Random01() - 0.5f) * SCREEN_HEIGHT, 0.0f };
		dust.velocity = { (Random01() - 0.5f) * DUST_SPEED, DUST_SPEED * (0.5f + Random01()), 0.0f };
		dust.phase = Random01() * Math::PI2;
		dust.sprite.Init("Assets/sprite/UI_Dot.DDS", dust.size, dust.size);
	}
	SoundList::Play(SoundId::PlayerSurface, 1.0f);
	return true;
}

void GameClear::InitCamera()
{
	m_cameraPosition = g_camera3D->GetPosition();
	m_baseViewAngle = g_camera3D->GetViewAngle();
	if (!m_hasFocus) {
		m_focus = m_cameraPosition + g_camera3D->GetForward() * FOCUS_FALLBACK_DISTANCE;
	}
}

void GameClear::UpdateCamera()
{
	Vector3 toFocus = m_focus - m_cameraPosition;
	float distance = max(toFocus.Length(), 1.0f);
	toFocus.Normalize();
	Vector3 right = Cross(Vector3::Up, toFocus);
	right.Normalize();

	float kick = START_KICK_ANGLE * expf(-m_timer * 10.0f) * cosf(m_timer * 20.0f);
	if (m_timer >= CONTACT_TIME) {
		float after = m_timer - CONTACT_TIME;
		kick += STAMP_KICK_ANGLE * expf(-after * 10.0f) * cosf(after * 18.0f);
	}
	float drift = DRIFT_ANGLE * sinf(m_timer * Math::PI2 / DRIFT_PERIOD);
	Vector3 target = m_focus;
	target += Vector3::Up * (tanf(Math::DegToRad(kick)) * distance);
	target += right * (tanf(Math::DegToRad(drift)) * distance);
	g_camera3D->SetPosition(m_cameraPosition);
	g_camera3D->SetTarget(target);
	g_camera3D->SetUp(Vector3::Up);
	float push = sinf(MathUtil::Clamp01(m_timer / PUSH_IN_TIME) * Math::PI * 0.5f);
	g_camera3D->SetViewAngle(m_baseViewAngle * (1.0f - PUSH_IN_RATE * push));
}

void GameClear::UpdateOverlay()
{
	float flash = FLASH_ALPHA * (1.0f - EaseOutQuad(Rate(m_timer, 0.0f, FLASH_TIME)));
	m_flash.SetMulColor({ 1.0f, 1.0f, 1.0f, flash });
	m_flash.Update();

	float grade = GRADE_ALPHA * EaseInOutSine(Rate(m_timer, GRADE_START, GRADE_TIME));
	grade += GRADE_BREATH_ALPHA * Rate(m_timer, LOCK_TIME, STAMP_START - LOCK_TIME);
	m_grade.SetMulColor(WithAlpha(GRADE_COLOR, grade));
	m_grade.Update();

	float barHeight = BAR_HEIGHT * EaseOutCubic(Rate(m_timer, BAR_START, BAR_TIME));
	if (m_isDecided) {
		float close = Rate(m_exitTimer, 0.0f, EXIT_BAR_TIME);
		barHeight += (SCREEN_HEIGHT * 0.5f - barHeight) * close * close * close;
	}
	m_barTop.SetScale({ 1.0f, barHeight, 1.0f });
	m_barTop.SetPosition({ 0.0f, SCREEN_HEIGHT * 0.5f - barHeight * 0.5f, 0.0f });
	m_barTop.SetMulColor(BAR_COLOR);
	m_barTop.Update();
	m_barBottom.SetScale({ 1.0f, barHeight, 1.0f });
	m_barBottom.SetPosition({ 0.0f, -SCREEN_HEIGHT * 0.5f + barHeight * 0.5f, 0.0f });
	m_barBottom.SetMulColor(BAR_COLOR);
	m_barBottom.Update();

	float band = EaseOutCubic(Rate(m_timer, BAND_START, BAND_TIME));
	m_band.SetMulColor(WithAlpha(BAND_COLOR, band * UiAlpha()));
	m_band.Update();
}

float GameClear::UiAlpha() const
{
	return m_isDecided ? 1.0f - Rate(m_exitTimer, 0.0f, EXIT_UI_FADE_TIME) : 1.0f;
}

void GameClear::UpdateTitle(const Vector3& shake)
{
	float ui = UiAlpha();
	float rule = EaseOutExpo(Rate(m_timer, TITLE_START, TITLE_TIME));
	m_titleRule.SetScale({ rule, 1.0f, 1.0f });
	m_titleRule.SetPosition({ RULE_POSITION.x + shake.x, RULE_POSITION.y + shake.y, 0.0f });
	m_titleRule.SetMulColor(WithAlpha(RULE_COLOR, ui));
	m_titleRule.Update();

	float title = EaseOutCubic(Rate(m_timer, TITLE_START, TITLE_TIME));
	m_titleText.SetPosition({ TITLE_POSITION.x + shake.x, TITLE_POSITION.y + (1.0f - title) * -TITLE_SLIDE + shake.y, 0.0f });
	m_titleText.SetColor(Premultiply(TITLE_COLOR, title * ui));
	m_titleText.SetShadowParam(true, 2.5f, Premultiply({ 0.0f, 0.0f, 0.0f, 0.6f }, title * ui));

	float subtitle = EaseOutCubic(Rate(m_timer, TITLE_START + SUBTITLE_DELAY, TITLE_TIME));
	m_subtitleText.SetPosition({ SUBTITLE_POSITION.x + shake.x, SUBTITLE_POSITION.y + (1.0f - subtitle) * -TITLE_SLIDE + shake.y, 0.0f });
	m_subtitleText.SetColor(Premultiply(SUBTITLE_COLOR, subtitle * ui));
}

void GameClear::SetTimeText(float value)
{
	int minutes = static_cast<int>(value) / SECONDS_PER_MINUTE;
	float seconds = value - static_cast<float>(minutes * SECONDS_PER_MINUTE);
	wchar_t text[16];
	swprintf_s(text, L"%02d:%05.2f", min(minutes, 99), seconds);
	for (int i = 0; i < TIME_DIGIT_NUM; i++) {
		wchar_t one[2] = { text[i], L'\0' };
		m_timeDigits[i].SetText(one);
	}
}

void GameClear::UpdateTime(const Vector3& shake)
{
	float ui = UiAlpha();
	float label = Rate(m_timer, TIME_LABEL_START, 0.25f);
	m_timeLabel.SetPosition({ TIME_LABEL_POSITION.x + shake.x, TIME_LABEL_POSITION.y + shake.y, 0.0f });
	m_timeLabel.SetColor(Premultiply(LABEL_COLOR, label * ui));

	float count = EaseOutQuart(Rate(m_timer, COUNT_START, COUNT_TIME));
	float value = m_totalTime * count;
	SetTimeText(value);
	int tickValue = static_cast<int>(value * 10.0f);
	if (count > 0.0f && count < 1.0f && tickValue != m_lastTickValue && m_tickCooldown <= 0.0f) {
		SoundList::Play(SoundId::MenuCursor, TICK_VOLUME);
		m_tickCooldown = TICK_INTERVAL;
		m_lastTickValue = tickValue;
	}

	float pop = 1.0f;
	if (m_timer >= LOCK_TIME) {
		pop = 1.0f + 0.08f * (1.0f - EaseOutQuad(Rate(m_timer, LOCK_TIME, LOCK_POP_TIME)));
	}
	float alpha = Rate(m_timer, COUNT_START, 0.2f) * ui;
	float x = TIME_POSITION.x;
	for (int i = 0; i < TIME_DIGIT_NUM; i++) {
		bool isSeparator = i == 2 || i == 5;
		m_timeDigits[i].SetScale(TIME_SCALE * pop);
		m_timeDigits[i].SetPosition({ TIME_POSITION.x + (x - TIME_POSITION.x) * pop + shake.x, TIME_POSITION.y + shake.y, 0.0f });
		m_timeDigits[i].SetColor(Premultiply(TIME_COLOR, alpha));
		m_timeDigits[i].SetShadowParam(true, 2.0f, Premultiply({ 0.0f, 0.0f, 0.0f, 0.6f }, alpha));
		x += isSeparator ? SEPARATOR_WIDTH : DIGIT_WIDTH;
	}
}

void GameClear::UpdateStamp(const Vector3& shake)
{
	float ui = UiAlpha();
	Vector3 center = STAMP_CENTER + shake;
	float letterScale = STAMP_FALL_SCALE;
	if (m_timer >= CONTACT_TIME) {
		float settle = Rate(m_timer, CONTACT_TIME, STAMP_SETTLE_TIME);
		letterScale = STAMP_CONTACT_SCALE + (1.0f - STAMP_CONTACT_SCALE) * MathUtil::EaseOutBack(settle);
	}
	else {
		float fall = Rate(m_timer, STAMP_START, STAMP_FALL_TIME);
		letterScale = STAMP_FALL_SCALE + (STAMP_CONTACT_SCALE - STAMP_FALL_SCALE) * fall * fall;
	}
	float letterAlpha = Rate(m_timer, STAMP_START, STAMP_FALL_TIME) * ui;

	float ringScale = letterScale;
	if (m_timer >= CONTACT_TIME) {
		ringScale = 1.0f + 0.15f * (1.0f - EaseOutCubic(Rate(m_timer, CONTACT_TIME, 0.2f)));
	}
	m_stampRing.SetPosition(center);
	m_stampRing.SetRotation(RotationZ(STAMP_ANGLE));
	m_stampRing.SetScale({ ringScale, ringScale, 1.0f });
	m_stampRing.SetMulColor(WithAlpha(m_rankColor, letterAlpha));
	m_stampRing.Update();

	m_rankLetter.SetPosition(center);
	m_rankLetter.SetRotation(RotationZ(STAMP_ANGLE));
	m_rankLetter.SetScale({ letterScale, letterScale, 1.0f });
	m_rankLetter.SetMulColor(WithAlpha(m_rankColor, letterAlpha));
	m_rankLetter.Update();

	float splat = EaseOutExpo(Rate(m_timer, CONTACT_TIME, 0.25f));
	float splatScale = 0.6f + 0.4f * splat;
	m_inkSplat.SetPosition(center);
	m_inkSplat.SetRotation(RotationZ(SPLAT_ANGLE));
	m_inkSplat.SetScale({ splatScale, splatScale, 1.0f });
	m_inkSplat.SetMulColor({ m_rankColor.x * 0.3f, m_rankColor.y * 0.25f, m_rankColor.z * 0.2f, 0.85f * splat * ui });
	m_inkSplat.Update();

	float flash = 1.0f - Rate(m_timer, CONTACT_TIME, 0.15f);
	m_rankFlash.SetPosition(center);
	m_rankFlash.SetRotation(RotationZ(STAMP_ANGLE));
	m_rankFlash.SetScale({ letterScale, letterScale, 1.0f });
	m_rankFlash.SetMulColor({ flash, flash, flash, flash });
	m_rankFlash.Update();

	float glowRate = RANK_GLOW_RATES[m_rankLevel];
	float glow = 0.0f;
	if (m_timer >= CONTACT_TIME) {
		float after = m_timer - CONTACT_TIME;
		glow = 0.35f + 0.55f * (1.0f - EaseOutQuad(MathUtil::Clamp01(after / 0.5f)));
		glow *= 1.0f + 0.08f * sinf(after * Math::PI2 / 3.0f);
	}
	m_rankGlow.SetPosition(center);
	m_rankGlow.SetMulColor(WithAlpha(m_rankColor, glow * glowRate * ui));
	m_rankGlow.Update();

	float label = Rate(m_timer, COMMENT_START, 0.3f);
	m_rankLabel.SetPosition({ RANK_LABEL_POSITION.x + shake.x, RANK_LABEL_POSITION.y + shake.y, 0.0f });
	m_rankLabel.SetColor(Premultiply(LABEL_COLOR, label * ui));
}

void GameClear::UpdateComment(const Vector3& shake)
{
	if (m_timer < COMMENT_START) {
		return;
	}
	int count = min(static_cast<int>((m_timer - COMMENT_START) / COMMENT_CHAR_TIME) + 1, static_cast<int>(m_comment.size()));
	m_commentText.SetText(m_comment.substr(0, count).c_str());
	m_commentText.SetPosition({ COMMENT_POSITION.x + shake.x, COMMENT_POSITION.y + shake.y, 0.0f });
	m_commentText.SetColor(Premultiply(TITLE_COLOR, UiAlpha()));
	m_commentText.SetShadowParam(true, 2.0f, Premultiply({ 0.0f, 0.0f, 0.0f, 0.6f }, UiAlpha()));
}

void GameClear::UpdatePrompt()
{
	float appear = Rate(m_timer, PROMPT_START, 0.3f);
	float pulse = 0.55f + 0.45f * (0.5f + 0.5f * sinf((m_timer - PROMPT_START) * Math::PI2 / 1.6f));
	float alpha = appear * (m_timer >= PROMPT_START + 0.3f ? pulse : 1.0f) * UiAlpha();
	float squash = m_isDecided ? 1.0f - 0.1f * (1.0f - Rate(m_exitTimer, 0.0f, 0.08f)) : 1.0f;
	m_buttonA.SetScale({ squash, squash, 1.0f });
	m_buttonA.SetMulColor({ 1.0f, 1.0f, 1.0f, alpha });
	m_buttonA.Update();
	m_promptText.SetColor(Premultiply(PROMPT_COLOR, alpha));
}

void GameClear::SpawnSparks()
{
	for (auto& spark : m_sparks) {
		float angle = Random01() * Math::PI2;
		spark.velocity = { cosf(angle), sinf(angle), 0.0f };
		spark.phase = angle;
		spark.size = 0.6f + Random01() * 0.8f;
		spark.life = SPARK_TIME * (0.7f + Random01() * 0.3f);
		spark.position = STAMP_CENTER;
	}
}

void GameClear::UpdateParticles(float deltaTime)
{
	for (auto& spark : m_sparks) {
		if (spark.life <= 0.0f) {
			continue;
		}
		spark.life -= deltaTime;
		float rate = 1.0f - MathUtil::Clamp01(spark.life / SPARK_TIME);
		Vector3 position = STAMP_CENTER + spark.velocity * (SPARK_DISTANCE * spark.size * EaseOutQuad(rate));
		Quaternion rotation;
		rotation.SetRotation(Vector3::AxisZ, spark.phase);
		spark.sprite.SetPosition(position);
		spark.sprite.SetRotation(rotation);
		spark.sprite.SetScale({ spark.size, spark.size, 1.0f });
		spark.sprite.SetMulColor(WithAlpha(m_rankColor, 1.0f - rate));
		spark.sprite.Update();
	}
	for (auto& dust : m_dusts) {
		dust.phase += deltaTime;
		dust.position += dust.velocity * deltaTime;
		if (dust.position.y > SCREEN_HEIGHT * 0.5f) {
			dust.position.y = -SCREEN_HEIGHT * 0.5f;
		}
		dust.sprite.SetPosition(dust.position);
		dust.sprite.SetMulColor(WithAlpha(DUST_COLOR, (0.15f + 0.1f * sinf(dust.phase)) * UiAlpha()));
		dust.sprite.Update();
	}
}

void GameClear::HandleInput()
{
	if (!g_pad[0]->IsTrigger(enButtonA) || m_timer - m_lastSkipTime < SKIP_GUARD_TIME) {
		return;
	}
	if (m_timer < STAMP_START) {
		m_timer = STAMP_START;
		m_lastSkipTime = m_timer;
		return;
	}
	if (m_timer < INPUT_START) {
		m_timer = INPUT_START;
		m_isStamped = true;
		m_lastSkipTime = m_timer;
		return;
	}
	m_isDecided = true;
	SoundList::Play(SoundId::MenuDecide, SoundList::MENU_VOLUME);
}

void GameClear::UpdateExit(float deltaTime)
{
	m_exitTimer += deltaTime;
	if (m_exitTimer < EXIT_BAR_TIME) {
		return;
	}
	if (!m_fade->IsFading() && !m_fade->IsBlack()) {
		m_fade->StartFadeOut(0.05f);
		return;
	}
	if (!m_fade->IsBlack()) {
		return;
	}
	Game* game = FindGO<Game>(ObjectName::GAME);
	if (game != nullptr) {
		DeleteGO(game);
	}
	NewGO<Title>(0, ObjectName::TITLE);
	m_fade->StartFadeIn(EXIT_FADE_IN_TIME);
	DeleteGO(this);
}

void GameClear::Update()
{
	float deltaTime = min(g_gameTime->GetFrameDeltaTime(), MAX_DELTA_TIME);
	if (m_tickCooldown > 0.0f) {
		m_tickCooldown -= deltaTime;
	}
	if (m_hitStop > 0.0f) {
		m_hitStop -= deltaTime;
	}
	else {
		float prevTimer = m_timer;
		m_timer += deltaTime;
		if (prevTimer < TITLE_START && m_timer >= TITLE_START) {
			SoundList::Play(SoundId::MenuDecide, SoundList::MENU_VOLUME * 0.6f);
		}
		if (prevTimer < LOCK_TIME && m_timer >= LOCK_TIME) {
			SoundList::Play(SoundId::MenuDecide, SoundList::MENU_VOLUME);
		}
		if (!m_isStamped && m_timer >= CONTACT_TIME) {
			m_isStamped = true;
			m_hitStop = HIT_STOP_TIME;
			m_shake = 1.0f;
			if (m_rankLevel == 0) {
				SpawnSparks();
			}
			SoundList::Play(SoundId::PlayerSurface, 1.0f);
			SoundList::Play(SoundId::MenuDecide, SoundList::MENU_VOLUME);
		}
	}
	m_shake *= expf(-SHAKE_DECAY * deltaTime);
	float shakeAmount = (m_rankLevel == 3 ? SHAKE_AMOUNT_SMALL : SHAKE_AMOUNT) * m_shake;
	Vector3 shake = { sinf(m_timer * 53.0f) * shakeAmount, cosf(m_timer * 47.0f) * shakeAmount, 0.0f };

	UpdateCamera();
	UpdateOverlay();
	UpdateTitle(shake);
	UpdateTime(shake);
	UpdateStamp(shake);
	UpdateComment(shake);
	UpdatePrompt();
	UpdateParticles(deltaTime);

	if (m_isDecided) {
		UpdateExit(deltaTime);
		return;
	}
	if (!m_fade->IsFading()) {
		HandleInput();
	}
}

void GameClear::Render(RenderContext& rc)
{
	m_grade.Draw(rc);
	m_band.Draw(rc);
	for (auto& dust : m_dusts) {
		dust.sprite.Draw(rc);
	}
	if (m_timer >= TITLE_START) {
		m_titleRule.Draw(rc);
		m_titleText.Draw(rc);
		m_subtitleText.Draw(rc);
	}
	if (m_timer >= TIME_LABEL_START) {
		m_timeLabel.Draw(rc);
	}
	if (m_timer >= COUNT_START) {
		for (auto& digit : m_timeDigits) {
			digit.Draw(rc);
		}
	}
	if (m_timer >= CONTACT_TIME) {
		m_rankGlow.Draw(rc);
		m_inkSplat.Draw(rc);
	}
	if (m_timer >= STAMP_START) {
		m_stampRing.Draw(rc);
		m_rankLetter.Draw(rc);
	}
	if (m_timer >= CONTACT_TIME && m_timer < CONTACT_TIME + 0.15f) {
		m_rankFlash.Draw(rc);
	}
	for (auto& spark : m_sparks) {
		if (spark.life > 0.0f) {
			spark.sprite.Draw(rc);
		}
	}
	if (m_timer >= COMMENT_START) {
		m_rankLabel.Draw(rc);
		m_commentText.Draw(rc);
	}
	m_barTop.Draw(rc);
	m_barBottom.Draw(rc);
	if (m_timer >= PROMPT_START) {
		m_buttonA.Draw(rc);
		m_promptText.Draw(rc);
	}
	if (m_timer < FLASH_TIME) {
		m_flash.Draw(rc);
	}
}
