#pragma once

class Fade : public IGameObject
{
public:
	static constexpr float DEFAULT_TIME = 0.8f;

	static Fade* Get();

	Fade();
	~Fade();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;

	void StartFadeOut(float time = DEFAULT_TIME, const Vector3& color = Vector3::Zero, const wchar_t* caption = nullptr);
	void StartFadeIn(float time = DEFAULT_TIME);
	bool IsFading() const
	{
		return m_state != enState_Idle;
	}
	bool IsBlack() const
	{
		return m_alpha >= 1.0f;
	}

private:
	enum EnState
	{
		enState_Idle,
		enState_FadeOut,
		enState_FadeIn,
	};

	void Apply();

	SpriteRender m_sprite;
	FontRender m_caption;
	bool m_hasCaption = false;
	EnState m_state = enState_Idle;
	float m_alpha = 0.0f;
	float m_time = DEFAULT_TIME;
	float m_timer = 0.0f;
	Vector3 m_color = Vector3::Zero;
};
