#include "stdafx.h"
#include "Fade.h"
#include "MathUtil.h"
#include "ObjectNames.h"
#include "DisplayFont.h"

namespace
{
	const float SCREEN_WIDTH = 1920.0f;
	const float SCREEN_HEIGHT = 1080.0f;
	const int FADE_PRIORITY = 10;
	const Vector3 CAPTION_POSITION = { 680.0f, -455.0f, 0.0f };
	const float CAPTION_SCALE = 0.85f * DisplayFont::SCALE;
	const Vector4 CAPTION_COLOR = { 0.95f, 0.82f, 0.55f, 1.0f };
	const float CAPTION_PULSE_SPEED = 3.0f;
}

Fade* Fade::Get()
{
	Fade* fade = FindGO<Fade>(ObjectName::FADE);
	if (fade == nullptr) {
		fade = NewGO<Fade>(FADE_PRIORITY, ObjectName::FADE);
	}
	return fade;
}

Fade::Fade()
{
}

Fade::~Fade()
{
}

bool Fade::Start()
{
	m_sprite.Init("Assets/sprite/UI_White.DDS", SCREEN_WIDTH, SCREEN_HEIGHT);
	m_caption.SetFontType(DisplayFont::TYPE);
	m_caption.SetPosition(CAPTION_POSITION);
	m_caption.SetScale(CAPTION_SCALE);
	m_caption.SetShadowParam(true, 2.0f, { 0.0f, 0.0f, 0.0f, 0.8f });
	Apply();
	return true;
}

void Fade::StartFadeOut(float time, const Vector3& color, const wchar_t* caption)
{
	m_state = enState_FadeOut;
	m_time = time;
	m_color = color;
	m_hasCaption = caption != nullptr;
	if (m_hasCaption) {
		m_caption.SetText(caption);
	}
}

void Fade::StartFadeIn(float time)
{
	m_state = enState_FadeIn;
	m_time = time;
}

void Fade::Update()
{
	float deltaTime = g_gameTime->GetFrameDeltaTime();
	m_timer += deltaTime;
	float step = deltaTime / max(m_time, 0.01f);
	if (m_state == enState_FadeOut) {
		m_alpha += step;
		if (m_alpha >= 1.0f) {
			m_alpha = 1.0f;
			m_state = enState_Idle;
		}
	}
	else if (m_state == enState_FadeIn) {
		m_alpha -= step;
		if (m_alpha <= 0.0f) {
			m_alpha = 0.0f;
			m_state = enState_Idle;
			m_hasCaption = false;
		}
	}
	Apply();
}

void Fade::Apply()
{
	float alpha = MathUtil::SmoothStep(m_alpha);
	m_sprite.SetMulColor({ m_color.x, m_color.y, m_color.z, alpha });
	m_sprite.Update();
	float pulse = 0.75f + 0.25f * sinf(m_timer * CAPTION_PULSE_SPEED);
	float captionAlpha = MathUtil::Clamp01((m_alpha - 0.6f) / 0.4f) * pulse;
	m_caption.SetColor({ CAPTION_COLOR.x, CAPTION_COLOR.y, CAPTION_COLOR.z, captionAlpha });
	m_caption.SetShadowParam(true, 2.0f, { 0.0f, 0.0f, 0.0f, 0.8f * captionAlpha });
}

void Fade::Render(RenderContext& rc)
{
	if (m_alpha <= 0.0f) {
		return;
	}
	m_sprite.Draw(rc);
	if (m_hasCaption) {
		m_caption.Draw(rc);
	}
}
