#include "stdafx.h"
#include "PlayerUI.h"
#include "Player.h"
#include "MathUtil.h"
#include "Boss.h"
#include "DisplayFont.h"

namespace
{
	const Vector4 WHITE = { 1.0f, 1.0f, 1.0f, 1.0f };
	const Vector4 TEXT_SHADOW_COLOR = { 0.0f, 0.0f, 0.0f, 0.55f };
	const float TEXT_SHADOW_OFFSET = 2.0f;
	const float DIGIT_WIDTH = 33.0f;
	const float SCOPE_FADE_START = 0.85f;
	const float CROSSHAIR_HIDE_AIM_RATE = 0.3f;

	const Vector3 VIGNETTE_POSITION = { 0.0f, 0.0f, 0.0f };
	const Vector2 VIGNETTE_SIZE = { 1920.0f, 1080.0f };
	const char* const GUIDE_ICON_PATHS[] = {
		"Assets/sprite/UI_ButtonB.DDS",
		"Assets/sprite/UI_ButtonX.DDS",
		"Assets/sprite/UI_ButtonLT.DDS",
		"Assets/sprite/UI_ButtonRT.DDS",
		"Assets/sprite/UI_ButtonLBRB.DDS",
	};
	const float GUIDE_ICON_WIDTH_RATES[] = { 1.0f, 1.0f, 1.0f, 1.0f, 2.0f };
	const float GUIDE_ICON_X = 878.0f;
	const float GUIDE_TOP_Y = 350.0f;
	const float GUIDE_ROW_SPACING = 54.0f;
	const Vector2 GUIDE_ICON_SIZE = { 46.0f, 46.0f };
	const float GUIDE_TEXT_SCALE = 0.6f;
	const float GUIDE_CHAR_WIDTH = 58.0f;
	const float GUIDE_TEXT_GAP = 12.0f;
	const float GUIDE_TEXT_OFFSET_Y = 16.0f;
	const float GUIDE_DIM_ALPHA = 0.4f;
	const float GUIDE_FADE_SPEED = 8.0f;
	const Vector4 VIGNETTE_COLOR = { 0.85f, 0.06f, 0.04f, 1.0f };
	const float DAMAGE_FLASH_DECAY = 3.0f;
	const float DAMAGE_FLASH_ALPHA = 0.75f;
	const float LOW_HP_ALPHA = 0.28f;
	const float LOW_HP_PULSE_SPEED = 5.0f;

	const Vector3 HP_SHADE_POSITION = { -700.0f, 454.0f, 0.0f };
	const Vector3 AMMO_SHADE_POSITION = { 700.0f, 454.0f, 0.0f };
	const Vector2 SHADE_SIZE = { 760.0f, 320.0f };
	const Vector4 SHADE_COLOR = { 1.0f, 1.0f, 1.0f, 0.35f };

	const Vector3 HP_LABEL_POSITION = { -900.0f, 480.0f, 0.0f };
	const float HP_LABEL_SCALE = 0.55f;
	const Vector4 HP_LABEL_COLOR = { 1.0f, 1.0f, 1.0f, 0.7f };
	const Vector3 HP_VALUE_POSITION = { -852.0f, 500.0f, 0.0f };
	const float HP_VALUE_SCALE = 1.2f;
	const Vector3 HP_BAR_POSITION = { -900.0f, 422.0f, 0.0f };
	const Vector2 HP_BAR_SIZE = { 340.0f, 12.0f };
	const Vector4 HP_BAR_BACK_COLOR = { 0.0f, 0.0f, 0.0f, 0.45f };
	const Vector4 HP_BAR_LAG_COLOR = { 1.0f, 0.85f, 0.75f, 0.85f };
	const Vector4 HP_BAR_COLOR = { 0.95f, 0.97f, 0.92f, 1.0f };
	const Vector4 HP_BAR_LOW_COLOR = { 1.0f, 0.3f, 0.22f, 1.0f };
	const float HP_LOW_RATE = 0.3f;
	const float HP_RATE_SPEED = 14.0f;
	const float HP_LAG_DELAY = 0.45f;
	const float HP_LAG_SPEED = 0.8f;
	const float HP_SHAKE_DECAY = 6.0f;
	const float HP_SHAKE_POWER = 9.0f;

	const float AMMO_PIP_RIGHT = 900.0f;
	const float AMMO_PIP_Y = 418.0f;
	const float AMMO_PIP_SPACING = 19.0f;
	const Vector2 AMMO_PIP_SIZE = { 16.0f, 32.0f };
	const Vector4 AMMO_PIP_COLOR = { 1.0f, 0.93f, 0.78f, 1.0f };
	const Vector4 AMMO_PIP_EMPTY_COLOR = { 1.0f, 1.0f, 1.0f, 0.16f };
	const float AMMO_PIP_POP_TIME = 0.18f;
	const float AMMO_TEXT_RIGHT = 900.0f;
	const float AMMO_VALUE_Y = 500.0f;
	const float AMMO_VALUE_SCALE = 1.2f;
	const float AMMO_SLASH_GAP = 4.0f;
	const Vector4 AMMO_LOW_COLOR = { 1.0f, 0.55f, 0.25f, 1.0f };
	const Vector4 AMMO_EMPTY_COLOR = { 1.0f, 0.28f, 0.22f, 1.0f };
	const int AMMO_LOW_NUM = 3;
	const Vector4 AMMO_MAX_COLOR = { 1.0f, 1.0f, 1.0f, 0.65f };
	const float AMMO_PUNCH_DECAY = 10.0f;
	const float AMMO_PUNCH_SCALE = 0.18f;
	const wchar_t* const AMMO_HINT_TEXT = L"B で潜ってリロード";
	const float AMMO_HINT_Y = -70.0f;
	const float AMMO_HINT_SCALE = 0.75f * DisplayFont::SCALE;
	const float AMMO_HINT_BLINK_SPEED = 6.0f;

	const Vector2 CROSS_LINE_SIZE = { 8.0f, 20.0f };
	const float CROSS_GAP = 11.0f;
	const float CROSS_SPREAD_GAP = 16.0f;
	const float CROSS_SPREAD_DECAY = 9.0f;
	const float CROSS_MOVE_SPREAD = 0.35f;
	const Vector2 CROSS_DOT_SIZE = { 12.0f, 12.0f };
	const Vector2 HIT_LINE_SIZE = { 8.0f, 24.0f };
	const float HIT_GAP = 15.0f;
	const float HIT_TIME = 0.22f;
	const float HIT_POP = 8.0f;
	const Vector4 HIT_COLOR = { 1.0f, 1.0f, 1.0f, 1.0f };
	const Vector4 HIT_KILL_COLOR = { 1.0f, 0.25f, 0.2f, 1.0f };

	const Vector3 STATUS_PILL_POSITION = { 0.0f, 438.0f, 0.0f };
	const Vector2 STATUS_PILL_SIZE = { 300.0f, 118.0f };
	const wchar_t* const STATUS_DIVE_TEXT = L"潜行中";
	const wchar_t* const STATUS_NO_SHOT_TEXT = L"射撃不可";
	const float STATUS_DIVE_Y = 488.0f;
	const float STATUS_NO_SHOT_Y = 438.0f;
	const float STATUS_TEXT_SCALE = 0.95f * DisplayFont::SCALE;
	const Vector4 STATUS_DIVE_COLOR = { 1.0f, 0.8f, 0.2f, 1.0f };
	const Vector4 STATUS_NO_SHOT_COLOR = { 1.0f, 1.0f, 1.0f, 0.8f };
	const float STATUS_FADE_SPEED = 6.0f;
	const float STATUS_SLIDE = 30.0f;

	const float RING_SIZE = 260.0f;
	const float RING_SEGMENT_ANGLE = 36.0f;
	const Vector4 RING_FILLED_COLOR = { 0.45f, 0.8f, 1.0f, 1.0f };
	const Vector4 RING_EMPTY_COLOR = { 1.0f, 1.0f, 1.0f, 0.18f };
	const float RING_POP_TIME = 0.2f;
	const float RING_POP_SCALE = 0.12f;
	const Vector3 RELOAD_LABEL_POSITION = { -84.0f, -142.0f, 0.0f };
	const float RELOAD_LABEL_SCALE = 0.8f;
	const Vector3 RELOAD_COUNT_POSITION = { -84.0f, -182.0f, 0.0f };
	const float RELOAD_COUNT_SCALE = 0.85f;
	const float RELOAD_FADE_SPEED = 8.0f;

	const float POPUP_LIFE = 1.2f;
	const float POPUP_FADE_START = 0.8f;
	const float POPUP_RISE = 40.0f;
	const float POPUP_SCALE = 0.9f;
	const float POPUP_BUMP = 0.45f;
	const float POPUP_BUMP_TIME = 0.12f;
	const float POPUP_FOLLOW_RATE = 12.0f;
	const Vector4 POPUP_COLOR = { 1.0f, 0.86f, 0.35f, 1.0f };
	const float POPUP_HEIGHT_OFFSET = 30.0f;

	const float MESSAGE_Y = 240.0f;
	const float MESSAGE_SCALE = 0.95f * DisplayFont::SCALE;
	const float MESSAGE_FADE_TIME = 0.4f;
	const float SURFACE_BLOCKED_MESSAGE_TIME = 1.2f;
	const Vector4 MESSAGE_COLOR = { 1.0f, 0.85f, 0.45f, 1.0f };

	const Vector3 ENEMY_COUNT_POSITION = { -900.0f, 392.0f, 0.0f };
	const float ENEMY_COUNT_SCALE = 0.6f;
	const Vector4 ENEMY_COUNT_COLOR = { 1.0f, 1.0f, 1.0f, 0.85f };
	const Vector4 ENEMY_CLEAR_COLOR = { 0.55f, 1.0f, 0.55f, 1.0f };
	const float OBJECTIVE_TEXT_X = -864.0f;
	const float OBJECTIVE_TOP_Y = 348.0f;
	const float OBJECTIVE_ROW_SPACING = 36.0f;
	const float OBJECTIVE_TEXT_SCALE = 0.55f;
	const float OBJECTIVE_CHAR_WIDTH = 27.0f;
	const float OBJECTIVE_STRIKE_OFFSET_Y = -16.0f;
	const float OBJECTIVE_BOX_OFFSET_Y = -15.0f;
	const float OBJECTIVE_BOX_X = -884.0f;
	const Vector2 OBJECTIVE_BOX_SIZE = { 30.0f, 30.0f };
	const float OBJECTIVE_STRIKE_BASE_WIDTH = 100.0f;
	const float OBJECTIVE_STRIKE_HEIGHT = 3.0f;
	const float OBJECTIVE_STRIKE_TIME = 0.35f;
	const float OBJECTIVE_FADE_SPEED = 6.0f;
	const Vector4 OBJECTIVE_TEXT_COLOR = { 1.0f, 1.0f, 1.0f, 0.95f };
	const Vector4 OBJECTIVE_DONE_COLOR = { 0.55f, 1.0f, 0.55f, 0.7f };
	const Vector4 OBJECTIVE_BOX_COLOR = { 1.0f, 0.85f, 0.5f, 1.0f };
	const Vector4 OBJECTIVE_DONE_BOX_COLOR = { 0.55f, 1.0f, 0.55f, 1.0f };

	const float BOSS_BAR_Y = 380.0f;
	const Vector2 BOSS_BAR_SIZE = { 640.0f, 16.0f };
	const Vector3 BOSS_LABEL_POSITION = { -320.0f, 425.0f, 0.0f };
	const float BOSS_LABEL_SCALE = 0.6f;
	const Vector4 BOSS_BAR_COLOR = { 1.0f, 0.35f, 0.25f, 1.0f };
	const Vector4 BOSS_LAG_COLOR = { 1.0f, 0.85f, 0.7f, 0.85f };
	const float BOSS_RATE_SPEED = 12.0f;
	const float BOSS_LAG_SPEED = 0.6f;
	const float BOSS_FADE_SPEED = 4.0f;

	const float AREA_LEFT = -860.0f;
	const float AREA_LABEL_Y = -250.0f;
	const float AREA_NAME_Y = -295.0f;
	const float AREA_LINE_Y = -385.0f;
	const float AREA_LABEL_SCALE = 0.7f * DisplayFont::SCALE;
	const float AREA_NAME_SCALE = 1.4f * DisplayFont::SCALE;
	const Vector2 AREA_LINE_SIZE = { 560.0f, 3.0f };
	const Vector2 AREA_SHADE_SIZE = { 1100.0f, 360.0f };
	const Vector3 AREA_SHADE_POSITION = { -640.0f, -330.0f, 0.0f };
	const Vector4 AREA_SHADE_COLOR = { 0.0f, 0.0f, 0.0f, 0.55f };
	const Vector4 AREA_LABEL_COLOR = { 1.0f, 0.75f, 0.35f, 1.0f };
	const Vector4 AREA_NAME_COLOR = { 1.0f, 0.95f, 0.85f, 1.0f };
	const float AREA_IN_TIME = 0.6f;
	const float AREA_HOLD_TIME = 2.6f;
	const float AREA_OUT_TIME = 0.7f;
	const float AREA_SLIDE = 40.0f;

	Vector3 MakePosition(float x, float y)
	{
		return { x, y, 0.0f };
	}

	Vector4 WithAlpha(const Vector4& color, float alpha)
	{
		return { color.x, color.y, color.z, color.w * alpha };
	}

	int CountDigits(int value)
	{
		int digits = 1;
		while (value >= 10) {
			value /= 10;
			digits++;
		}
		return digits;
	}

	void InitSprite(SpriteRender& sprite, const char* path, const Vector2& size, const Vector3& position)
	{
		sprite.Init(path, size.x, size.y);
		sprite.SetPosition(position);
		sprite.Update();
	}

	void InitText(FontRender& font, const wchar_t* text, const Vector3& position, float scale, const Vector4& color, enFontType fontType)
	{
		font.SetFontType(fontType);
		font.SetText(text);
		font.SetPosition(position);
		font.SetScale(scale);
		font.SetColor(color);
		font.SetShadowParam(true, TEXT_SHADOW_OFFSET, TEXT_SHADOW_COLOR);
	}

	void SetTextAlpha(FontRender& font, const Vector4& color, float alpha)
	{
		font.SetColor(WithAlpha(color, alpha));
		font.SetShadowParam(true, TEXT_SHADOW_OFFSET, WithAlpha(TEXT_SHADOW_COLOR, alpha));
	}
}

PlayerUI::PlayerUI()
{
}

PlayerUI::~PlayerUI()
{
}

bool PlayerUI::Start()
{
	InitSprite(m_vignette, "Assets/sprite/UI_Vignette.DDS", VIGNETTE_SIZE, VIGNETTE_POSITION);
	m_vignette.SetMulColor(WithAlpha(VIGNETTE_COLOR, 0.0f));
	m_vignette.Update();
	InitSprite(m_scope, "Assets/sprite/UI_Scope.DDS", VIGNETTE_SIZE, VIGNETTE_POSITION);
	InitSprite(m_switchFade, "Assets/sprite/UI_White.DDS", VIGNETTE_SIZE, VIGNETTE_POSITION);
	m_switchFade.SetMulColor({ 0.0f, 0.0f, 0.0f, 0.0f });
	m_switchFade.Update();

	InitHp();
	InitAmmo();
	InitCrosshair();
	InitStatus();
	InitReload();
	InitGuide();

	for (auto& popup : m_damagePopups) {
		InitText(popup.font, L"", Vector3::Zero, POPUP_SCALE, POPUP_COLOR, enFontType::Bold);
	}
	InitText(m_messageText, L"", MakePosition(0.0f, MESSAGE_Y), MESSAGE_SCALE, MESSAGE_COLOR, DisplayFont::TYPE);
	InitStageInfo();
	InitAreaTitle();
	return true;
}

void PlayerUI::InitAreaTitle()
{
	InitSprite(m_areaShade, "Assets/sprite/UI_Shade.DDS", AREA_SHADE_SIZE, AREA_SHADE_POSITION);
	InitSprite(m_areaLine, "Assets/sprite/UI_White.DDS", AREA_LINE_SIZE, MakePosition(AREA_LEFT, AREA_LINE_Y));
	m_areaLabel.SetFontType(DisplayFont::TYPE);
	m_areaLabel.SetScale(AREA_LABEL_SCALE);
	m_areaName.SetFontType(DisplayFont::TYPE);
	m_areaName.SetScale(AREA_NAME_SCALE);
	UpdateAreaTitle(0.0f);
}

void PlayerUI::ShowAreaTitle(const wchar_t* label, const wchar_t* name, float delay)
{
	m_stageLabel = label;
	m_enemyCount = -1;
	m_areaLabel.SetText(label);
	m_areaName.SetText(name);
	m_areaTimer = -delay;
	m_isAreaTitleActive = true;
}

void PlayerUI::UpdateAreaTitle(float deltaTime)
{
	if (!m_isAreaTitleActive) {
		return;
	}
	m_areaTimer += deltaTime;
	float t = m_areaTimer;
	float inRate = MathUtil::Clamp01(t / AREA_IN_TIME);
	float outRate = MathUtil::Clamp01((t - AREA_IN_TIME - AREA_HOLD_TIME) / AREA_OUT_TIME);
	float alpha = MathUtil::SmoothStep(inRate) * (1.0f - MathUtil::SmoothStep(outRate));
	float slide = (1.0f - MathUtil::SmoothStep(inRate)) * AREA_SLIDE;
	if (t > AREA_IN_TIME + AREA_HOLD_TIME + AREA_OUT_TIME) {
		m_isAreaTitleActive = false;
		alpha = 0.0f;
	}

	m_areaShade.SetMulColor(WithAlpha(AREA_SHADE_COLOR, alpha));
	m_areaShade.Update();
	m_areaLabel.SetPosition(MakePosition(AREA_LEFT + slide, AREA_LABEL_Y));
	SetTextAlpha(m_areaLabel, AREA_LABEL_COLOR, alpha);
	m_areaName.SetPosition(MakePosition(AREA_LEFT + slide * 1.6f, AREA_NAME_Y));
	SetTextAlpha(m_areaName, AREA_NAME_COLOR, alpha);

	float lineRate = MathUtil::SmoothStep(MathUtil::Clamp01((t - 0.2f) / 0.7f));
	m_areaLine.SetScale({ lineRate, 1.0f, 1.0f });
	m_areaLine.SetPosition(MakePosition(AREA_LEFT + AREA_LINE_SIZE.x * lineRate * 0.5f, AREA_LINE_Y));
	m_areaLine.SetMulColor(WithAlpha(AREA_LABEL_COLOR, alpha * 0.9f));
	m_areaLine.Update();
}

void PlayerUI::InitHp()
{
	InitSprite(m_hpShade, "Assets/sprite/UI_Shade.DDS", SHADE_SIZE, HP_SHADE_POSITION);
	m_hpShade.SetMulColor(SHADE_COLOR);
	m_hpShade.Update();

	SpriteRender* bars[] = { &m_hpBarBack, &m_hpBarLag, &m_hpBar };
	const Vector4 colors[] = { HP_BAR_BACK_COLOR, HP_BAR_LAG_COLOR, HP_BAR_COLOR };
	for (int i = 0; i < 3; i++) {
		bars[i]->Init("Assets/sprite/UI_Bar.DDS", HP_BAR_SIZE.x, HP_BAR_SIZE.y);
		bars[i]->SetPivot({ 0.0f, 0.5f });
		bars[i]->SetPosition(HP_BAR_POSITION);
		bars[i]->SetMulColor(colors[i]);
		bars[i]->Update();
	}

	InitText(m_hpLabel, L"HP", HP_LABEL_POSITION, HP_LABEL_SCALE, HP_LABEL_COLOR, enFontType::Bold);
	InitText(m_hpValue, L"", HP_VALUE_POSITION, HP_VALUE_SCALE, WHITE, enFontType::Bold);
}

void PlayerUI::InitAmmo()
{
	InitSprite(m_ammoShade, "Assets/sprite/UI_Shade.DDS", SHADE_SIZE, AMMO_SHADE_POSITION);
	m_ammoShade.SetMulColor(SHADE_COLOR);
	m_ammoShade.Update();

	for (int i = 0; i < AMMO_PIP_NUM; i++) {
		float x = AMMO_PIP_RIGHT - (AMMO_PIP_NUM - 1 - i) * AMMO_PIP_SPACING;
		InitSprite(m_ammoPips[i], "Assets/sprite/UI_Pip.DDS", AMMO_PIP_SIZE, MakePosition(x, AMMO_PIP_Y));
	}

	InitText(m_ammoValue, L"", MakePosition(AMMO_TEXT_RIGHT, AMMO_VALUE_Y), AMMO_VALUE_SCALE, WHITE, enFontType::Bold);
	InitText(m_ammoMax, L"", MakePosition(AMMO_TEXT_RIGHT, AMMO_VALUE_Y), AMMO_VALUE_SCALE, AMMO_MAX_COLOR, enFontType::Bold);
	InitText(m_ammoHint, AMMO_HINT_TEXT, MakePosition(DisplayFont::MeasureCenterX(AMMO_HINT_TEXT, AMMO_HINT_SCALE), AMMO_HINT_Y), AMMO_HINT_SCALE, AMMO_EMPTY_COLOR, DisplayFont::TYPE);
}

void PlayerUI::InitCrosshair()
{
	for (int i = 0; i < CROSS_LINE_NUM; i++) {
		Quaternion rotation;
		rotation.SetRotationDegZ(90.0f * i);
		m_crossLines[i].Init("Assets/sprite/UI_CrossLine.DDS", CROSS_LINE_SIZE.x, CROSS_LINE_SIZE.y);
		m_crossLines[i].SetRotation(rotation);

		Quaternion hitRotation;
		hitRotation.SetRotationDegZ(45.0f + 90.0f * i);
		m_hitLines[i].Init("Assets/sprite/UI_HitLine.DDS", HIT_LINE_SIZE.x, HIT_LINE_SIZE.y);
		m_hitLines[i].SetRotation(hitRotation);
	}
	InitSprite(m_crossDot, "Assets/sprite/UI_Dot.DDS", CROSS_DOT_SIZE, Vector3::Zero);
}

void PlayerUI::InitStatus()
{
	InitSprite(m_statusPill, "Assets/sprite/UI_Pill.DDS", STATUS_PILL_SIZE, STATUS_PILL_POSITION);
	InitText(m_statusDiveText, STATUS_DIVE_TEXT, MakePosition(0.0f, STATUS_DIVE_Y), STATUS_TEXT_SCALE, STATUS_DIVE_COLOR, DisplayFont::TYPE);
	InitText(m_statusNoShotText, STATUS_NO_SHOT_TEXT, MakePosition(0.0f, STATUS_NO_SHOT_Y), STATUS_TEXT_SCALE, STATUS_NO_SHOT_COLOR, DisplayFont::TYPE);
}

void PlayerUI::InitReload()
{
	InitSprite(m_ringBack, "Assets/sprite/UI_RingBack.DDS", { RING_SIZE, RING_SIZE }, Vector3::Zero);
	for (int i = 0; i < RELOAD_SEGMENT_NUM; i++) {
		Quaternion rotation;
		rotation.SetRotationDegZ(-RING_SEGMENT_ANGLE * i);
		m_ringSegments[i].Init("Assets/sprite/UI_RingSegment.DDS", RING_SIZE, RING_SIZE);
		m_ringSegments[i].SetRotation(rotation);
		m_ringSegments[i].SetMulColor(RING_EMPTY_COLOR);
		m_ringSegments[i].Update();
	}
	InitText(m_reloadLabel, L"RELOAD", RELOAD_LABEL_POSITION, RELOAD_LABEL_SCALE, RING_FILLED_COLOR, enFontType::Bold);
	InitText(m_reloadCount, L"", RELOAD_COUNT_POSITION, RELOAD_COUNT_SCALE, WHITE, enFontType::Bold);
}

void PlayerUI::NotifyHit(const void* source, const Vector3& worldPosition, int damage, bool isKill)
{
	m_hitTimer = HIT_TIME;
	m_isHitKill = isKill;

	Vector3 position = worldPosition;
	position.y += POPUP_HEIGHT_OFFSET;

	DamagePopup* target = nullptr;
	for (auto& popup : m_damagePopups) {
		if (popup.isActive && popup.source == source) {
			target = &popup;
			break;
		}
	}
	if (target == nullptr) {
		target = &m_damagePopups[0];
		for (auto& popup : m_damagePopups) {
			if (!popup.isActive) {
				target = &popup;
				break;
			}
			if (popup.timer > target->timer) {
				target = &popup;
			}
		}
		target->source = source;
		target->total = 0;
		target->worldPosition = position;
		target->isActive = true;
	}

	target->total += damage;
	target->targetPosition = position;
	target->timer = 0.0f;
	target->bumpTimer = 0.0f;
	target->digits = CountDigits(target->total);

	wchar_t text[16];
	swprintf_s(text, L"%d", target->total);
	target->font.SetText(text);
}

void PlayerUI::ShowMessage(const wchar_t* text, float duration)
{
	m_messageText.SetText(text);
	m_messageText.SetPosition(MakePosition(DisplayFont::MeasureCenterX(text, MESSAGE_SCALE), MESSAGE_Y));
	m_messageTimer = duration;
}

void PlayerUI::UpdateMessage(float deltaTime)
{
	if (m_messageTimer <= 0.0f) {
		return;
	}
	m_messageTimer -= deltaTime;
	SetTextAlpha(m_messageText, MESSAGE_COLOR, MathUtil::Clamp01(m_messageTimer / MESSAGE_FADE_TIME));
}

void PlayerUI::Update()
{
	if (m_player == nullptr) {
		return;
	}
	float deltaTime = g_gameTime->GetFrameDeltaTime();

	if (m_player->ConsumeSurfaceBlockedFlag()) {
		ShowMessage(L"天井が低くて浮上できない", SURFACE_BLOCKED_MESSAGE_TIME);
	}
	UpdateVignette(deltaTime);
	UpdateSwitchFade();
	UpdateHp(deltaTime);
	UpdateAmmo(deltaTime);
	UpdateCrosshair(deltaTime);
	UpdateStatus(deltaTime);
	UpdateReload(deltaTime);
	UpdateGuide(deltaTime);
	UpdateDamagePopups(deltaTime);
	UpdateScope();
	UpdateMessage(deltaTime);
	UpdateBossHp(deltaTime);
	UpdateObjectives(deltaTime);
	UpdateAreaTitle(deltaTime);
}

void PlayerUI::SetObjective(int index, const wchar_t* text, bool isDone)
{
	if (index < 0 || index >= OBJECTIVE_NUM) {
		return;
	}
	ObjectiveLine& line = m_objectives[index];
	if (text == nullptr) {
		line.isVisible = false;
		return;
	}
	if (!line.isVisible || line.text != text) {
		if (!line.isVisible) {
			line.alpha = 0.0f;
		}
		line.text = text;
		line.font.SetText(text);
		line.isVisible = true;
	}
	line.isDone = isDone;
}

void PlayerUI::UpdateObjectives(float deltaTime)
{
	for (auto& line : m_objectives) {
		line.alpha = MathUtil::Damp(line.alpha, line.isVisible ? 1.0f : 0.0f, OBJECTIVE_FADE_SPEED, deltaTime);
		if (line.isDone) {
			line.strikeRate = min(1.0f, line.strikeRate + deltaTime / OBJECTIVE_STRIKE_TIME);
		}
		else {
			line.strikeRate = 0.0f;
		}
		const Vector4& color = line.isDone ? OBJECTIVE_DONE_COLOR : OBJECTIVE_TEXT_COLOR;
		SetTextAlpha(line.font, color, line.alpha);
		SpriteRender& box = line.isDone ? line.boxChecked : line.box;
		box.SetMulColor(WithAlpha(line.isDone ? OBJECTIVE_DONE_BOX_COLOR : OBJECTIVE_BOX_COLOR, line.alpha));
		box.Update();
		float width = static_cast<float>(line.text.size()) * OBJECTIVE_CHAR_WIDTH;
		line.strike.SetScale({ width / OBJECTIVE_STRIKE_BASE_WIDTH * MathUtil::SmoothStep(line.strikeRate), 1.0f, 1.0f });
		line.strike.SetMulColor(WithAlpha(OBJECTIVE_DONE_COLOR, line.alpha));
		line.strike.Update();
	}
}

void PlayerUI::InitGuide()
{
	for (int i = 0; i < GUIDE_ROW_NUM; i++) {
		Vector3 iconPosition = MakePosition(GUIDE_ICON_X, GUIDE_TOP_Y - GUIDE_ROW_SPACING * i);
		for (int button = 0; button < enGuideButton_Num; button++) {
			float widthRate = GUIDE_ICON_WIDTH_RATES[button];
			Vector2 size = { GUIDE_ICON_SIZE.x * widthRate, GUIDE_ICON_SIZE.y };
			Vector3 position = MakePosition(GUIDE_ICON_X - GUIDE_ICON_SIZE.x * 0.5f * (widthRate - 1.0f), GUIDE_TOP_Y - GUIDE_ROW_SPACING * i);
			InitSprite(m_guideRows[i].icons[button], GUIDE_ICON_PATHS[button], size, position);
		}
		InitText(m_guideRows[i].label, L"", iconPosition, GUIDE_TEXT_SCALE, WHITE, enFontType::Bold);
	}
}

void PlayerUI::UpdateGuide(float deltaTime)
{
	GuideEntry entries[GUIDE_ROW_NUM];
	int count = 0;
	if (m_player->IsDiving()) {
		entries[count++] = { enGuideButton_B, L"浮上する", false };
	}
	else {
		entries[count++] = { enGuideButton_RT, L"射撃", m_player->GetAmmo() <= 0 };
		entries[count++] = { enGuideButton_LT, L"スコープ", false };
		entries[count++] = { enGuideButton_LBRB, L"リーン", false };
		entries[count++] = { enGuideButton_B, L"潜る", false };
	}

	float target = m_player->IsSwitching() || m_player->IsDead() ? 0.0f : 1.0f;
	m_guideAlpha = MathUtil::Damp(m_guideAlpha, target, GUIDE_FADE_SPEED, deltaTime);

	for (int i = 0; i < GUIDE_ROW_NUM; i++) {
		GuideRow& row = m_guideRows[i];
		int entryIndex = i;
		row.isVisible = entryIndex < count && m_guideAlpha > 0.01f;
		if (!row.isVisible) {
			continue;
		}
		const GuideEntry& entry = entries[entryIndex];
		row.button = entry.button;
		row.isDim = entry.isDim;
		float alpha = m_guideAlpha * (entry.isDim ? GUIDE_DIM_ALPHA : 1.0f);
		SpriteRender& icon = row.icons[row.button];
		icon.SetMulColor(WithAlpha(WHITE, alpha));
		icon.Update();

		float y = GUIDE_TOP_Y - GUIDE_ROW_SPACING * i;
		float width = static_cast<float>(wcslen(entry.text)) * GUIDE_CHAR_WIDTH * GUIDE_TEXT_SCALE;
		float iconLeft = GUIDE_ICON_X + GUIDE_ICON_SIZE.x * 0.5f - GUIDE_ICON_SIZE.x * GUIDE_ICON_WIDTH_RATES[row.button];
		float x = iconLeft - GUIDE_TEXT_GAP - width;
		row.label.SetText(entry.text);
		row.label.SetPosition(MakePosition(x, y + GUIDE_TEXT_OFFSET_Y));
		SetTextAlpha(row.label, WHITE, alpha);
	}
}

void PlayerUI::UpdateSwitchFade()
{
	float darkness = m_player->GetSwitchDarkness();
	m_isSwitchFadeVisible = darkness > 0.0f;
	if (!m_isSwitchFadeVisible) {
		return;
	}
	m_switchFade.SetMulColor({ 0.0f, 0.0f, 0.0f, darkness });
	m_switchFade.Update();
}

void PlayerUI::UpdateVignette(float deltaTime)
{
	m_damageFlash = MathUtil::Damp(m_damageFlash, 0.0f, DAMAGE_FLASH_DECAY, deltaTime);

	float alpha = m_damageFlash * DAMAGE_FLASH_ALPHA;
	float rate = static_cast<float>(m_player->GetHp()) / static_cast<float>(m_player->GetMaxHp());
	if (rate <= HP_LOW_RATE) {
		m_lowHpPulse += deltaTime * LOW_HP_PULSE_SPEED;
		alpha += LOW_HP_ALPHA * (0.6f + 0.4f * sinf(m_lowHpPulse));
	}
	m_vignette.SetMulColor(WithAlpha(VIGNETTE_COLOR, MathUtil::Clamp01(alpha)));
	m_vignette.Update();
}

void PlayerUI::UpdateHp(float deltaTime)
{
	int hp = m_player->GetHp();
	float targetRate = static_cast<float>(hp) / static_cast<float>(m_player->GetMaxHp());

	if (m_lastHp >= 0 && hp < m_lastHp) {
		m_damageFlash = 1.0f;
		m_hpShake = 1.0f;
		m_hpLagDelay = HP_LAG_DELAY;
	}
	if (m_lastHp < 0) {
		m_hpRate = targetRate;
		m_hpLagRate = targetRate;
	}
	m_lastHp = hp;

	m_hpRate = MathUtil::Damp(m_hpRate, targetRate, HP_RATE_SPEED, deltaTime);
	if (m_hpLagDelay > 0.0f) {
		m_hpLagDelay -= deltaTime;
	}
	else if (m_hpLagRate > m_hpRate) {
		m_hpLagRate -= HP_LAG_SPEED * deltaTime;
	}
	if (m_hpLagRate < m_hpRate) {
		m_hpLagRate = m_hpRate;
	}
	m_hpShake = MathUtil::Damp(m_hpShake, 0.0f, HP_SHAKE_DECAY, deltaTime);

	float shakeX = sinf(m_hpShake * 60.0f) * m_hpShake * HP_SHAKE_POWER;
	Vector3 shake = MakePosition(shakeX, 0.0f);
	bool isLow = targetRate <= HP_LOW_RATE;

	m_hpBarBack.SetPosition(HP_BAR_POSITION + shake);
	m_hpBarBack.Update();
	m_hpBarLag.SetPosition(HP_BAR_POSITION + shake);
	m_hpBarLag.SetScale({ m_hpLagRate, 1.0f, 1.0f });
	m_hpBarLag.Update();
	m_hpBar.SetPosition(HP_BAR_POSITION + shake);
	m_hpBar.SetScale({ m_hpRate, 1.0f, 1.0f });
	m_hpBar.SetMulColor(isLow ? HP_BAR_LOW_COLOR : HP_BAR_COLOR);
	m_hpBar.Update();

	wchar_t text[16];
	swprintf_s(text, L"%d", hp);
	m_hpValue.SetText(text);
	m_hpValue.SetPosition(HP_VALUE_POSITION + shake);
	m_hpValue.SetColor(isLow ? HP_BAR_LOW_COLOR : WHITE);
	m_hpLabel.SetPosition(HP_LABEL_POSITION + shake);
}

void PlayerUI::UpdateAmmo(float deltaTime)
{
	int ammo = m_player->GetAmmo();
	if (m_lastAmmo >= 0 && ammo < m_lastAmmo) {
		for (int i = ammo; i < m_lastAmmo && i < AMMO_PIP_NUM; i++) {
			m_ammoPipPop[i] = AMMO_PIP_POP_TIME;
		}
		m_ammoPunch = 1.0f;
	}
	m_lastAmmo = ammo;
	m_ammoPunch = MathUtil::Damp(m_ammoPunch, 0.0f, AMMO_PUNCH_DECAY, deltaTime);

	for (int i = 0; i < AMMO_PIP_NUM; i++) {
		float x = AMMO_PIP_RIGHT - (AMMO_PIP_NUM - 1 - i) * AMMO_PIP_SPACING;
		float pop = 0.0f;
		if (m_ammoPipPop[i] > 0.0f) {
			m_ammoPipPop[i] -= deltaTime;
			pop = MathUtil::Clamp01(m_ammoPipPop[i] / AMMO_PIP_POP_TIME);
		}
		bool isFilled = i < ammo;
		Vector4 color = isFilled ? AMMO_PIP_COLOR : AMMO_PIP_EMPTY_COLOR;
		if (pop > 0.0f) {
			color = WithAlpha(AMMO_PIP_COLOR, pop);
		}
		m_ammoPips[i].SetPosition(MakePosition(x, AMMO_PIP_Y + pop * 14.0f));
		m_ammoPips[i].SetScale({ 1.0f + pop * 0.3f, 1.0f + pop * 0.3f, 1.0f });
		m_ammoPips[i].SetMulColor(color);
		m_ammoPips[i].Update();
	}

	int maxAmmo = m_player->GetMaxAmmo();
	float maxX = AMMO_TEXT_RIGHT - (CountDigits(maxAmmo) + 1) * DIGIT_WIDTH * AMMO_VALUE_SCALE;
	wchar_t text[16];
	swprintf_s(text, L"/%d", maxAmmo);
	m_ammoMax.SetText(text);
	m_ammoMax.SetPosition(MakePosition(maxX, AMMO_VALUE_Y));

	float scale = AMMO_VALUE_SCALE * (1.0f + m_ammoPunch * AMMO_PUNCH_SCALE);
	float width = CountDigits(ammo) * DIGIT_WIDTH * scale;
	float rise = (scale - AMMO_VALUE_SCALE) * 20.0f;
	swprintf_s(text, L"%d", ammo);
	m_ammoValue.SetText(text);
	m_ammoValue.SetScale(scale);
	m_ammoValue.SetPosition(MakePosition(maxX - AMMO_SLASH_GAP - width, AMMO_VALUE_Y + rise));
	if (ammo == 0) {
		m_ammoValue.SetColor(AMMO_EMPTY_COLOR);
	}
	else if (ammo <= AMMO_LOW_NUM) {
		m_ammoValue.SetColor(AMMO_LOW_COLOR);
	}
	else {
		m_ammoValue.SetColor(WHITE);
	}

	m_isHintVisible = ammo == 0 && !m_player->IsDiving() && !m_player->IsSwitching();
	if (m_isHintVisible) {
		m_hintBlink += deltaTime * AMMO_HINT_BLINK_SPEED;
		SetTextAlpha(m_ammoHint, AMMO_EMPTY_COLOR, 0.55f + 0.45f * sinf(m_hintBlink));
	}
	else {
		m_hintBlink = 0.0f;
	}
}

void PlayerUI::UpdateCrosshair(float deltaTime)
{
	m_isCrosshairVisible = !m_player->IsDiving() && !m_player->IsSwitching() && m_player->GetAimRate() < CROSSHAIR_HIDE_AIM_RATE;

	float targetSpread = m_player->IsMoving() ? CROSS_MOVE_SPREAD : 0.0f;
	if (m_player->ConsumeShotFlag()) {
		m_spread = 1.0f;
	}
	m_spread = MathUtil::Damp(m_spread, targetSpread, CROSS_SPREAD_DECAY, deltaTime);

	float gap = CROSS_GAP + m_spread * CROSS_SPREAD_GAP;
	const Vector3 directions[] = { { 0.0f, 1.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, { 0.0f, -1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } };
	for (int i = 0; i < CROSS_LINE_NUM; i++) {
		m_crossLines[i].SetPosition(directions[i] * (gap + CROSS_LINE_SIZE.y * 0.5f));
		m_crossLines[i].Update();
	}
	m_crossDot.Update();

	if (m_hitTimer > 0.0f) {
		m_hitTimer -= deltaTime;
	}
	float hitRate = MathUtil::Clamp01(m_hitTimer / HIT_TIME);
	const Vector3 hitDirections[] = { { -0.7071f, 0.7071f, 0.0f }, { -0.7071f, -0.7071f, 0.0f }, { 0.7071f, -0.7071f, 0.0f }, { 0.7071f, 0.7071f, 0.0f } };
	Vector4 hitColor = WithAlpha(m_isHitKill ? HIT_KILL_COLOR : HIT_COLOR, hitRate);
	for (int i = 0; i < CROSS_LINE_NUM; i++) {
		float distance = HIT_GAP + HIT_LINE_SIZE.y * 0.5f + hitRate * HIT_POP;
		m_hitLines[i].SetPosition(hitDirections[i] * distance);
		m_hitLines[i].SetMulColor(hitColor);
		m_hitLines[i].Update();
	}
}

void PlayerUI::UpdateStatus(float deltaTime)
{
	float target = m_player->IsDiving() ? 1.0f : 0.0f;
	m_statusAlpha = MathUtil::Damp(m_statusAlpha, target, STATUS_FADE_SPEED, deltaTime);

	Vector3 slide = MakePosition(0.0f, (1.0f - m_statusAlpha) * STATUS_SLIDE);
	m_statusPill.SetPosition(STATUS_PILL_POSITION + slide);
	m_statusPill.SetMulColor(WithAlpha(WHITE, m_statusAlpha));
	m_statusPill.Update();
	m_statusDiveText.SetPosition(MakePosition(DisplayFont::MeasureCenterX(STATUS_DIVE_TEXT, STATUS_TEXT_SCALE), STATUS_DIVE_Y) + slide);
	SetTextAlpha(m_statusDiveText, STATUS_DIVE_COLOR, m_statusAlpha);
	m_statusNoShotText.SetPosition(MakePosition(DisplayFont::MeasureCenterX(STATUS_NO_SHOT_TEXT, STATUS_TEXT_SCALE), STATUS_NO_SHOT_Y) + slide);
	SetTextAlpha(m_statusNoShotText, STATUS_NO_SHOT_COLOR, m_statusAlpha);
}

void PlayerUI::UpdateReload(float deltaTime)
{
	float target = m_player->IsReloading() ? 1.0f : 0.0f;
	m_reloadAlpha = MathUtil::Damp(m_reloadAlpha, target, RELOAD_FADE_SPEED, deltaTime);

	int ammo = m_player->GetAmmo();
	if (m_lastReloadAmmo >= 0 && ammo > m_lastReloadAmmo && m_player->IsReloading()) {
		for (int i = m_lastReloadAmmo; i < ammo && i < RELOAD_SEGMENT_NUM; i++) {
			m_ringSegmentPop[i] = RING_POP_TIME;
		}
	}
	m_lastReloadAmmo = ammo;

	float ringScale = 0.85f + 0.15f * m_reloadAlpha;
	m_ringBack.SetScale({ ringScale, ringScale, 1.0f });
	m_ringBack.SetMulColor(WithAlpha(WHITE, m_reloadAlpha));
	m_ringBack.Update();

	for (int i = 0; i < RELOAD_SEGMENT_NUM; i++) {
		float pop = 0.0f;
		if (m_ringSegmentPop[i] > 0.0f) {
			m_ringSegmentPop[i] -= deltaTime;
			pop = MathUtil::Clamp01(m_ringSegmentPop[i] / RING_POP_TIME);
		}
		float scale = ringScale * (1.0f + pop * RING_POP_SCALE);
		Vector4 color = i < ammo ? RING_FILLED_COLOR : RING_EMPTY_COLOR;
		if (pop > 0.0f) {
			color = WHITE;
		}
		m_ringSegments[i].SetScale({ scale, scale, 1.0f });
		m_ringSegments[i].SetMulColor(WithAlpha(color, m_reloadAlpha));
		m_ringSegments[i].Update();
	}

	wchar_t text[32];
	swprintf_s(text, L"%d / %d", ammo, m_player->GetMaxAmmo());
	m_reloadCount.SetText(text);
	SetTextAlpha(m_reloadLabel, RING_FILLED_COLOR, m_reloadAlpha);
	SetTextAlpha(m_reloadCount, WHITE, m_reloadAlpha);
}

void PlayerUI::UpdateDamagePopups(float deltaTime)
{
	Vector3 cameraPosition = g_camera3D->GetPosition();
	Vector3 cameraForward = g_camera3D->GetForward();

	for (auto& popup : m_damagePopups) {
		popup.isVisible = false;
		if (!popup.isActive) {
			continue;
		}
		popup.timer += deltaTime;
		popup.bumpTimer += deltaTime;
		if (popup.timer >= POPUP_LIFE) {
			popup.isActive = false;
			popup.source = nullptr;
			continue;
		}
		popup.worldPosition += (popup.targetPosition - popup.worldPosition) * min(1.0f, POPUP_FOLLOW_RATE * deltaTime);

		Vector3 toPopup = popup.worldPosition - cameraPosition;
		if (toPopup.Dot(cameraForward) <= 0.0f) {
			continue;
		}

		Vector2 screen;
		g_camera3D->CalcScreenPositionFromWorldPosition(screen, popup.worldPosition);

		float fade = MathUtil::Clamp01((popup.timer - POPUP_FADE_START) / (POPUP_LIFE - POPUP_FADE_START));
		float bump = 1.0f - MathUtil::Clamp01(popup.bumpTimer / POPUP_BUMP_TIME);
		float scale = POPUP_SCALE * (1.0f + POPUP_BUMP * bump * bump);
		float rise = POPUP_RISE * fade * fade;
		float alpha = 1.0f - fade;
		float width = popup.digits * DIGIT_WIDTH * scale;

		popup.font.SetScale(scale);
		popup.font.SetPosition(MakePosition(screen.x - width * 0.5f, screen.y + rise + 20.0f * scale));
		SetTextAlpha(popup.font, POPUP_COLOR, alpha);
		popup.isVisible = true;
	}
}

void PlayerUI::UpdateScope()
{
	m_scopeAlpha = MathUtil::Clamp01((m_player->GetAimRate() - SCOPE_FADE_START) / (1.0f - SCOPE_FADE_START));
	m_scope.SetMulColor(WithAlpha(WHITE, m_scopeAlpha));
	m_scope.Update();
}

void PlayerUI::Render(RenderContext& rc)
{
	if (m_isHidden) {
		return;
	}
	if (m_scopeAlpha > 0.0f) {
		m_scope.Draw(rc);
	}
	m_vignette.Draw(rc);
	if (m_isSwitchFadeVisible) {
		m_switchFade.Draw(rc);
	}

	m_hpShade.Draw(rc);
	m_ammoShade.Draw(rc);

	m_hpBarBack.Draw(rc);
	m_hpBarLag.Draw(rc);
	m_hpBar.Draw(rc);
	m_hpLabel.Draw(rc);
	m_hpValue.Draw(rc);

	for (auto& pip : m_ammoPips) {
		pip.Draw(rc);
	}
	m_ammoValue.Draw(rc);
	m_ammoMax.Draw(rc);

	for (auto& row : m_guideRows) {
		if (row.isVisible) {
			row.icons[row.button].Draw(rc);
			row.label.Draw(rc);
		}
	}

	if (m_isCrosshairVisible) {
		for (auto& line : m_crossLines) {
			line.Draw(rc);
		}
		m_crossDot.Draw(rc);
		if (m_hitTimer > 0.0f) {
			for (auto& line : m_hitLines) {
				line.Draw(rc);
			}
		}
	}
	if (m_isHintVisible) {
		m_ammoHint.Draw(rc);
	}

	if (m_statusAlpha > 0.01f) {
		m_statusPill.Draw(rc);
		m_statusDiveText.Draw(rc);
		m_statusNoShotText.Draw(rc);
	}

	if (m_reloadAlpha > 0.01f) {
		m_ringBack.Draw(rc);
		for (auto& segment : m_ringSegments) {
			segment.Draw(rc);
		}
		m_reloadLabel.Draw(rc);
		m_reloadCount.Draw(rc);
	}

	for (auto& popup : m_damagePopups) {
		if (popup.isVisible) {
			popup.font.Draw(rc);
		}
	}

	if (m_messageTimer > 0.0f) {
		m_messageText.Draw(rc);
	}
	if (m_isAreaTitleActive && m_areaTimer > 0.0f) {
		m_areaShade.Draw(rc);
		m_areaLine.Draw(rc);
		m_areaLabel.Draw(rc);
		m_areaName.Draw(rc);
	}
	if (m_isEnemyCountVisible) {
		m_enemyCountText.Draw(rc);
	}
	for (auto& line : m_objectives) {
		if (line.alpha <= 0.01f) {
			continue;
		}
		if (line.isDone) {
			line.boxChecked.Draw(rc);
		}
		else {
			line.box.Draw(rc);
		}
		line.font.Draw(rc);
		if (line.strikeRate > 0.0f) {
			line.strike.Draw(rc);
		}
	}
	if (m_bossAlpha > 0.01f) {
		m_bossBarBack.Draw(rc);
		m_bossBarLag.Draw(rc);
		m_bossBar.Draw(rc);
		m_bossLabel.Draw(rc);
	}
}

void PlayerUI::InitStageInfo()
{
	InitText(m_enemyCountText, L"", ENEMY_COUNT_POSITION, ENEMY_COUNT_SCALE, ENEMY_COUNT_COLOR, enFontType::Bold);
	for (int i = 0; i < OBJECTIVE_NUM; i++) {
		ObjectiveLine& line = m_objectives[i];
		float y = OBJECTIVE_TOP_Y - OBJECTIVE_ROW_SPACING * i;
		InitText(line.font, L"", MakePosition(OBJECTIVE_TEXT_X, y), OBJECTIVE_TEXT_SCALE, WithAlpha(OBJECTIVE_TEXT_COLOR, 0.0f), enFontType::Bold);
		Vector3 boxPosition = MakePosition(OBJECTIVE_BOX_X, y + OBJECTIVE_BOX_OFFSET_Y);
		InitSprite(line.box, "Assets/sprite/UI_CheckBox.DDS", OBJECTIVE_BOX_SIZE, boxPosition);
		InitSprite(line.boxChecked, "Assets/sprite/UI_CheckBoxOn.DDS", OBJECTIVE_BOX_SIZE, boxPosition);
		line.strike.Init("Assets/sprite/UI_White.DDS", OBJECTIVE_STRIKE_BASE_WIDTH, OBJECTIVE_STRIKE_HEIGHT);
		line.strike.SetPivot({ 0.0f, 0.5f });
		line.strike.SetPosition(MakePosition(OBJECTIVE_TEXT_X, y + OBJECTIVE_STRIKE_OFFSET_Y));
		line.strike.Update();
	}

	SpriteRender* bars[] = { &m_bossBarBack, &m_bossBarLag, &m_bossBar };
	const Vector4 colors[] = { HP_BAR_BACK_COLOR, BOSS_LAG_COLOR, BOSS_BAR_COLOR };
	for (int i = 0; i < 3; i++) {
		bars[i]->Init("Assets/sprite/UI_Bar.DDS", BOSS_BAR_SIZE.x, BOSS_BAR_SIZE.y);
		bars[i]->SetPivot({ 0.0f, 0.5f });
		bars[i]->SetPosition(MakePosition(-BOSS_BAR_SIZE.x * 0.5f, BOSS_BAR_Y));
		bars[i]->SetMulColor(colors[i]);
		bars[i]->Update();
	}
	InitText(m_bossLabel, L"砂賊の頭目",BOSS_LABEL_POSITION, BOSS_LABEL_SCALE, WHITE, enFontType::Bold);
}

void PlayerUI::SetEnemyCount(int count, bool hasEnemies)
{
	m_isEnemyCountVisible = true;
	int shownCount = hasEnemies ? count : -2;
	if (shownCount == m_enemyCount) {
		return;
	}
	m_enemyCount = shownCount;
	wchar_t text[64];
	if (!hasEnemies) {
		swprintf_s(text, L"%s", m_stageLabel);
		m_enemyCountText.SetColor(ENEMY_COUNT_COLOR);
	}
	else if (count > 0) {
		swprintf_s(text, L"%s   残りの敵 %d", m_stageLabel, count);
		m_enemyCountText.SetColor(ENEMY_COUNT_COLOR);
	}
	else {
		swprintf_s(text, L"%s   敵を全滅させた", m_stageLabel);
		m_enemyCountText.SetColor(ENEMY_CLEAR_COLOR);
	}
	m_enemyCountText.SetText(text);
}

void PlayerUI::UpdateBossHp(float deltaTime)
{
	bool isVisible = m_boss != nullptr && m_boss->IsBattle() && !m_boss->IsDead();
	m_bossAlpha = MathUtil::Damp(m_bossAlpha, isVisible ? 1.0f : 0.0f, BOSS_FADE_SPEED, deltaTime);
	if (m_boss == nullptr || m_bossAlpha <= 0.01f) {
		return;
	}
	float targetRate = MathUtil::Clamp01(static_cast<float>(m_boss->GetHp()) / static_cast<float>(m_boss->GetMaxHp()));
	m_bossRate = MathUtil::Damp(m_bossRate, targetRate, BOSS_RATE_SPEED, deltaTime);
	if (m_bossLagRate > m_bossRate) {
		m_bossLagRate = max(m_bossRate, m_bossLagRate - BOSS_LAG_SPEED * deltaTime);
	}
	else {
		m_bossLagRate = m_bossRate;
	}
	m_bossBarBack.SetMulColor(WithAlpha(HP_BAR_BACK_COLOR, m_bossAlpha));
	m_bossBarBack.Update();
	m_bossBarLag.SetScale({ m_bossLagRate, 1.0f, 1.0f });
	m_bossBarLag.SetMulColor(WithAlpha(BOSS_LAG_COLOR, m_bossAlpha));
	m_bossBarLag.Update();
	m_bossBar.SetScale({ m_bossRate, 1.0f, 1.0f });
	m_bossBar.SetMulColor(WithAlpha(BOSS_BAR_COLOR, m_bossAlpha));
	m_bossBar.Update();
	SetTextAlpha(m_bossLabel, WHITE, m_bossAlpha);
}