#include "stdafx.h"
#include "GameClear.h"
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
	const Vector4 BACKGROUND_COLOR = { 0.07f, 0.05f, 0.03f, 1.0f };
	const Vector4 VIGNETTE_COLOR = { 0.0f, 0.0f, 0.0f, 0.7f };

	const Vector3 TITLE_POSITION = { -325.0f, 380.0f, 0.0f };
	const float TITLE_SCALE = 2.6f;
	const float TITLE_POP_SCALE = 1.35f;
	const float TITLE_TIME = 0.6f;
	const Vector4 TITLE_COLOR = { 1.0f, 0.8f, 0.35f, 1.0f };
	const Vector3 TITLE_LINE_POSITION = { 0.0f, 250.0f, 0.0f };
	const Vector2 TITLE_LINE_SIZE = { 1100.0f, 4.0f };
	const float TITLE_LINE_START = 0.3f;
	const float TITLE_LINE_TIME = 0.6f;

	const float ROW_LABEL_X = -560.0f;
	const float ROW_VALUE_X = -60.0f;
	const float ROW_TOP_Y = 150.0f;
	const float ROW_SPACING = 95.0f;
	const float ROW_SCALE = 1.1f;
	const float ROW_START = 0.9f;
	const float ROW_INTERVAL = 0.45f;
	const float ROW_SLIDE_TIME = 0.35f;
	const float ROW_SLIDE_DISTANCE = 90.0f;
	const float ROW_COUNT_TIME = 1.0f;
	const Vector4 ROW_LABEL_COLOR = { 0.85f, 0.75f, 0.6f, 1.0f };
	const Vector4 ROW_VALUE_COLOR = { 1.0f, 1.0f, 1.0f, 1.0f };
	const wchar_t* const ROW_LABELS[] = {
		L"クリアタイム",
		L"倒した敵",
		L"リトライ",
	};
	const float TICK_VOLUME = 0.25f;
	const float TICK_INTERVAL = 0.06f;

	const float RANK_START = ROW_START + ROW_INTERVAL * 2.0f + ROW_COUNT_TIME + 0.5f;
	const float RANK_SLAM_TIME = 0.22f;
	const float RANK_SLAM_SCALE = 3.0f;
	const Vector3 RANK_CENTER = { 400.0f, 40.0f, 0.0f };
	const float RANK_SCALE = 4.0f;
	const float RANK_HALF_WIDTH = 13.0f;
	const float RANK_HALF_HEIGHT = 20.0f;
	const Vector3 RANK_LABEL_POSITION = { 330.0f, 175.0f, 0.0f };
	const Vector2 RANK_GLOW_SIZE = { 620.0f, 460.0f };
	const float SHAKE_AMOUNT = 14.0f;
	const float SHAKE_DECAY = 7.0f;

	const Vector3 COMMENT_POSITION = { 230.0f, -130.0f, 0.0f };
	const float COMMENT_SCALE = 0.9f;
	const float COMMENT_START = RANK_START + 0.5f;
	const Vector4 COMMENT_COLOR = { 0.95f, 0.88f, 0.7f, 1.0f };

	const Vector3 NEXT_POSITION = { -190.0f, -340.0f, 0.0f };
	const float NEXT_SCALE = 1.0f;
	const float NEXT_START = RANK_START + 1.3f;
	const float BLINK_SPEED = 3.0f;

	const float SPARK_MIN_SPEED = 300.0f;
	const float SPARK_MAX_SPEED = 750.0f;
	const float SPARK_GRAVITY = 900.0f;
	const float SPARK_LIFE = 0.9f;
	const float DUST_MIN_SPEED = 15.0f;
	const float DUST_MAX_SPEED = 55.0f;
	const Vector4 DUST_COLOR = { 1.0f, 0.82f, 0.55f, 1.0f };
	const int SECONDS_PER_MINUTE = 60;

	struct RankRule
	{
		const wchar_t* rank;
		float maxTime;
		int maxRetry;
		Vector4 color;
		const wchar_t* comment;
	};
	const RankRule RANK_RULES[] = {
		{ L"S", 300.0f, 0, { 1.0f, 0.85f, 0.25f, 1.0f }, L"完璧な狩りだった" },
		{ L"A", 600.0f, 1, { 1.0f, 0.45f, 0.3f, 1.0f }, L"見事な潜入だった" },
		{ L"B", 600.0f, 3, { 0.45f, 0.75f, 1.0f, 1.0f }, L"任務完了" },
	};
	const RankRule LOWEST_RANK = { L"C", 0.0f, 0, { 0.75f, 0.75f, 0.75f, 1.0f }, L"次はもっと静かに狩ろう" };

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
}

GameClear::GameClear()
{
}

GameClear::~GameClear()
{
}

bool GameClear::Start()
{
	m_fade = Fade::Get();
	GameFlow* flow = GameFlow::Get();
	float totalTime = flow->GetTotalTime();
	int retryCount = flow->GetRetryCount();

	m_background.Init("Assets/sprite/UI_White.DDS", SCREEN_WIDTH, SCREEN_HEIGHT);
	m_background.SetMulColor(BACKGROUND_COLOR);
	m_background.Update();
	m_vignette.Init("Assets/sprite/UI_Vignette.DDS", SCREEN_WIDTH, SCREEN_HEIGHT);
	m_vignette.SetMulColor(VIGNETTE_COLOR);
	m_vignette.Update();
	m_titleLine.Init("Assets/sprite/UI_White.DDS", TITLE_LINE_SIZE.x, TITLE_LINE_SIZE.y);
	m_rankGlow.Init("Assets/sprite/UI_Shade.DDS", RANK_GLOW_SIZE.x, RANK_GLOW_SIZE.y);
	m_rankGlow.SetPosition(RANK_CENTER);

	m_titleText.SetText(L"GAME CLEAR");

	const RankRule* rank = &LOWEST_RANK;
	for (const RankRule& rule : RANK_RULES) {
		if (totalTime <= rule.maxTime && retryCount <= rule.maxRetry) {
			rank = &rule;
			break;
		}
	}
	m_rankColor = rank->color;
	m_rankLabel.SetText(L"RANK");
	m_rankLabel.SetPosition(RANK_LABEL_POSITION);
	m_rankText.SetText(rank->rank);
	m_commentText.SetFontType(enFontType::Bold);
	m_commentText.SetText(rank->comment);
	m_commentText.SetPosition(COMMENT_POSITION);
	m_commentText.SetScale(COMMENT_SCALE);

	m_rows[0].target = totalTime;
	m_rows[1].target = static_cast<float>(flow->GetKilledSoldierTotal() + 1);
	m_rows[2].target = static_cast<float>(retryCount);
	InitRows();

	m_nextText.SetFontType(enFontType::Bold);
	m_nextText.SetText(L"A  タイトルへ");
	m_nextText.SetPosition(NEXT_POSITION);
	m_nextText.SetScale(NEXT_SCALE);

	for (auto& dust : m_dusts) {
		InitDust(dust, true);
	}
	for (auto& spark : m_sparks) {
		spark.sprite.Init("Assets/sprite/UI_Dot.DDS", 1.0f, 1.0f);
	}
	return true;
}

void GameClear::InitRows()
{
	for (int i = 0; i < ROW_NUM; i++) {
		m_rows[i].label.SetFontType(enFontType::Bold);
		m_rows[i].label.SetText(ROW_LABELS[i]);
		m_rows[i].label.SetScale(ROW_SCALE);
		m_rows[i].label.SetShadowParam(true, 2.0f, { 0.0f, 0.0f, 0.0f, 0.6f });
		m_rows[i].value.SetScale(ROW_SCALE);
		m_rows[i].value.SetShadowParam(true, 2.0f, { 0.0f, 0.0f, 0.0f, 0.6f });
	}
}

void GameClear::InitDust(Particle& dust, bool isRandomHeight)
{
	dust.size = 4.0f + Random01() * 10.0f;
	dust.position.x = (Random01() - 0.5f) * SCREEN_WIDTH;
	dust.position.y = isRandomHeight ? (Random01() - 0.5f) * SCREEN_HEIGHT : -SCREEN_HEIGHT * 0.5f - dust.size;
	dust.velocity.x = (Random01() - 0.4f) * DUST_MIN_SPEED;
	dust.velocity.y = DUST_MIN_SPEED + Random01() * (DUST_MAX_SPEED - DUST_MIN_SPEED);
	dust.alpha = 0.1f + Random01() * 0.35f;
	dust.phase = Random01() * Math::PI2;
	dust.sprite.Init("Assets/sprite/UI_Dot.DDS", dust.size, dust.size);
}

void GameClear::FormatRowValue(int index, float value, wchar_t* text, size_t size) const
{
	if (index == 0) {
		int minutes = static_cast<int>(value) / SECONDS_PER_MINUTE;
		float seconds = value - static_cast<float>(minutes * SECONDS_PER_MINUTE);
		swprintf_s(text, size, L"%02d:%05.2f", minutes, seconds);
	}
	else if (index == 1) {
		swprintf_s(text, size, L"%d人", static_cast<int>(value + 0.5f));
	}
	else {
		swprintf_s(text, size, L"%d回", static_cast<int>(value + 0.5f));
	}
}

void GameClear::UpdateTitle(const Vector3& shake)
{
	float rate = MathUtil::Clamp01(m_timer / TITLE_TIME);
	float scale = TITLE_SCALE * (1.0f + (TITLE_POP_SCALE - 1.0f) * (1.0f - EaseOutCubic(rate)));
	m_titleText.SetScale(scale);
	m_titleText.SetPosition({ TITLE_POSITION.x * scale / TITLE_SCALE + shake.x, TITLE_POSITION.y + shake.y, 0.0f });
	m_titleText.SetColor(WithAlpha(TITLE_COLOR, rate));
	m_titleText.SetShadowParam(true, 3.0f, { 0.0f, 0.0f, 0.0f, 0.7f * rate * rate });

	float lineRate = EaseOutCubic(MathUtil::Clamp01((m_timer - TITLE_LINE_START) / TITLE_LINE_TIME));
	m_titleLine.SetScale({ lineRate, 1.0f, 1.0f });
	m_titleLine.SetPosition(TITLE_LINE_POSITION + shake);
	m_titleLine.SetMulColor(WithAlpha(TITLE_COLOR, 0.8f * lineRate));
	m_titleLine.Update();
}

void GameClear::UpdateRows(const Vector3& shake)
{
	for (int i = 0; i < ROW_NUM; i++) {
		Row& row = m_rows[i];
		float start = ROW_START + ROW_INTERVAL * i;
		float slide = EaseOutCubic(MathUtil::Clamp01((m_timer - start) / ROW_SLIDE_TIME));
		float y = ROW_TOP_Y - ROW_SPACING * i;
		float offset = (1.0f - slide) * -ROW_SLIDE_DISTANCE;
		row.label.SetPosition({ ROW_LABEL_X + offset + shake.x, y + shake.y, 0.0f });
		row.label.SetColor(WithAlpha(ROW_LABEL_COLOR, slide));
		row.value.SetPosition({ ROW_VALUE_X + offset + shake.x, y + shake.y, 0.0f });
		row.value.SetColor(WithAlpha(ROW_VALUE_COLOR, slide));

		float countRate = EaseOutCubic(MathUtil::Clamp01((m_timer - start - ROW_SLIDE_TIME * 0.5f) / ROW_COUNT_TIME));
		float value = row.target * countRate;
		wchar_t text[32];
		FormatRowValue(i, value, text, 32);
		row.value.SetText(text);

		int shown = static_cast<int>(value);
		if (slide > 0.0f && shown != row.lastShown) {
			if (row.lastShown >= 0 && m_tickCooldown <= 0.0f && countRate < 1.0f) {
				SoundList::Play(SoundId::MenuCursor, TICK_VOLUME);
				m_tickCooldown = TICK_INTERVAL;
			}
			row.lastShown = shown;
		}
	}
}

void GameClear::UpdateRank(const Vector3& shake)
{
	bool isShown = m_timer >= RANK_START;
	if (isShown && !m_isRankShown) {
		m_isRankShown = true;
	}
	float slamRate = MathUtil::Clamp01((m_timer - RANK_START) / RANK_SLAM_TIME);
	float scale = RANK_SCALE * (1.0f + (RANK_SLAM_SCALE - 1.0f) * (1.0f - slamRate * slamRate));
	m_rankText.SetScale(scale);
	m_rankText.SetPosition({ RANK_CENTER.x - RANK_HALF_WIDTH * scale + shake.x, RANK_CENTER.y + RANK_HALF_HEIGHT * scale + shake.y, 0.0f });
	m_rankText.SetColor(WithAlpha(m_rankColor, isShown ? slamRate : 0.0f));
	m_rankText.SetShadowParam(true, 4.0f, { 0.0f, 0.0f, 0.0f, isShown ? 0.8f * slamRate : 0.0f });
	m_rankLabel.SetPosition(RANK_LABEL_POSITION + shake);
	m_rankLabel.SetColor({ 1.0f, 1.0f, 1.0f, isShown ? 1.0f : 0.0f });

	float afterSlam = m_timer - RANK_START - RANK_SLAM_TIME;
	float glow = 0.0f;
	if (afterSlam >= 0.0f) {
		glow = 0.25f + 0.75f * expf(-afterSlam * 3.0f) + 0.05f * sinf(m_timer * 2.0f);
	}
	m_rankGlow.SetMulColor({ m_rankColor.x, m_rankColor.y * 0.85f, m_rankColor.z * 0.6f, glow * 0.6f });
	m_rankGlow.SetScale({ 1.0f + 0.3f * expf(-max(afterSlam, 0.0f) * 4.0f), 1.0f, 1.0f });
	m_rankGlow.Update();

	float commentRate = MathUtil::Clamp01((m_timer - COMMENT_START) / 0.5f);
	m_commentText.SetPosition({ COMMENT_POSITION.x + shake.x, COMMENT_POSITION.y + shake.y - (1.0f - EaseOutCubic(commentRate)) * 20.0f, 0.0f });
	m_commentText.SetColor(WithAlpha(COMMENT_COLOR, commentRate));
}

void GameClear::SpawnSparks()
{
	for (auto& spark : m_sparks) {
		float angle = Random01() * Math::PI2;
		float speed = SPARK_MIN_SPEED + Random01() * (SPARK_MAX_SPEED - SPARK_MIN_SPEED);
		spark.position = RANK_CENTER;
		spark.velocity = { cosf(angle) * speed, sinf(angle) * speed + 200.0f, 0.0f };
		spark.size = 6.0f + Random01() * 10.0f;
		spark.life = SPARK_LIFE * (0.6f + Random01() * 0.4f);
	}
}

void GameClear::UpdateParticles(float deltaTime)
{
	for (auto& spark : m_sparks) {
		if (spark.life <= 0.0f) {
			continue;
		}
		spark.life -= deltaTime;
		spark.velocity.y -= SPARK_GRAVITY * deltaTime;
		spark.position += spark.velocity * deltaTime;
		float rate = MathUtil::Clamp01(spark.life / SPARK_LIFE);
		spark.sprite.SetPosition(spark.position);
		spark.sprite.SetScale({ spark.size * rate, spark.size * rate, 1.0f });
		spark.sprite.SetMulColor(WithAlpha(m_rankColor, rate));
		spark.sprite.Update();
	}
	for (auto& dust : m_dusts) {
		dust.phase += deltaTime;
		dust.position += dust.velocity * deltaTime;
		dust.position.x += sinf(dust.phase * 1.3f) * 25.0f * deltaTime;
		if (dust.position.y > SCREEN_HEIGHT * 0.5f + dust.size) {
			InitDust(dust, false);
		}
		dust.sprite.SetPosition(dust.position);
		dust.sprite.SetMulColor(WithAlpha(DUST_COLOR, dust.alpha * (0.7f + 0.3f * sinf(dust.phase * 2.0f))));
		dust.sprite.Update();
	}
}

void GameClear::Update()
{
	float deltaTime = g_gameTime->GetFrameDeltaTime();
	if (m_isDecided) {
		UpdateParticles(deltaTime);
		if (m_fade->IsBlack()) {
			NewGO<Title>(0, ObjectName::TITLE);
			m_fade->StartFadeIn();
			DeleteGO(this);
		}
		return;
	}

	float prevTimer = m_timer;
	m_timer += deltaTime;
	if (m_tickCooldown > 0.0f) {
		m_tickCooldown -= deltaTime;
	}
	if (prevTimer < RANK_START + RANK_SLAM_TIME && m_timer >= RANK_START + RANK_SLAM_TIME) {
		m_shake = 1.0f;
		SpawnSparks();
		SoundList::Play(SoundId::PlayerSurface, 1.0f);
		SoundList::Play(SoundId::MenuDecide, SoundList::MENU_VOLUME);
	}
	m_shake *= expf(-SHAKE_DECAY * deltaTime);
	Vector3 shake = {
		sinf(m_timer * 53.0f) * SHAKE_AMOUNT * m_shake,
		cosf(m_timer * 47.0f) * SHAKE_AMOUNT * m_shake,
		0.0f,
	};

	UpdateTitle(shake);
	UpdateRows(shake);
	UpdateRank(shake);
	UpdateParticles(deltaTime);

	float wave = (sinf((m_timer - NEXT_START) * BLINK_SPEED) + 1.0f) * 0.5f;
	m_nextText.SetColor({ 1.0f, 1.0f, 1.0f, m_timer >= NEXT_START ? 0.35f + 0.65f * wave : 0.0f });

	if (m_fade->IsFading() || !g_pad[0]->IsTrigger(enButtonA)) {
		return;
	}
	if (m_timer < NEXT_START) {
		if (m_timer < RANK_START) {
			m_timer = RANK_START;
		}
		else {
			m_timer = NEXT_START;
		}
		return;
	}
	m_isDecided = true;
	m_fade->StartFadeOut(1.0f);
	SoundList::Play(SoundId::MenuDecide, SoundList::MENU_VOLUME);
}

void GameClear::Render(RenderContext& rc)
{
	m_background.Draw(rc);
	for (auto& dust : m_dusts) {
		dust.sprite.Draw(rc);
	}
	m_rankGlow.Draw(rc);
	m_vignette.Draw(rc);
	m_titleLine.Draw(rc);
	m_titleText.Draw(rc);
	for (auto& row : m_rows) {
		row.label.Draw(rc);
		row.value.Draw(rc);
	}
	for (auto& spark : m_sparks) {
		if (spark.life > 0.0f) {
			spark.sprite.Draw(rc);
		}
	}
	m_rankLabel.Draw(rc);
	m_rankText.Draw(rc);
	m_commentText.Draw(rc);
	m_nextText.Draw(rc);
}
