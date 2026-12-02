#pragma once

class Fade;

class GameClear : public IGameObject
{
public:
	GameClear();
	~GameClear();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;

	void SetFocus(const Vector3& focus)
	{
		m_focus = focus;
		m_hasFocus = true;
	}

private:
	static const int TIME_DIGIT_NUM = 8;
	static const int SPARK_NUM = 12;
	static const int DUST_NUM = 5;

	struct Particle
	{
		SpriteRender sprite;
		Vector3 position = Vector3::Zero;
		Vector3 velocity = Vector3::Zero;
		float size = 1.0f;
		float life = 0.0f;
		float phase = 0.0f;
	};

	void InitCamera();
	void UpdateCamera();
	void UpdateOverlay();
	void UpdateTitle(const Vector3& shake);
	void UpdateTime(const Vector3& shake);
	void UpdateStamp(const Vector3& shake);
	void UpdateComment(const Vector3& shake);
	void UpdatePrompt();
	void UpdateParticles(float deltaTime);
	void UpdateExit(float deltaTime);
	void SpawnSparks();
	void SetTimeText(float value);
	void HandleInput();
	float UiAlpha() const;

	Fade* m_fade = nullptr;
	SpriteRender m_flash;
	SpriteRender m_grade;
	SpriteRender m_barTop;
	SpriteRender m_barBottom;
	SpriteRender m_band;
	SpriteRender m_titleRule;
	SpriteRender m_inkSplat;
	SpriteRender m_stampRing;
	SpriteRender m_rankLetter;
	SpriteRender m_rankFlash;
	SpriteRender m_rankGlow;
	SpriteRender m_buttonA;
	FontRender m_titleText;
	FontRender m_subtitleText;
	FontRender m_timeLabel;
	FontRender m_timeDigits[TIME_DIGIT_NUM];
	FontRender m_rankLabel;
	FontRender m_commentText;
	FontRender m_promptText;
	Particle m_sparks[SPARK_NUM];
	Particle m_dusts[DUST_NUM];
	std::wstring m_comment;
	Vector4 m_rankColor = Vector4::White;
	int m_rankLevel = 0;
	float m_totalTime = 0.0f;
	float m_timer = 0.0f;
	float m_hitStop = 0.0f;
	float m_shake = 0.0f;
	float m_lastSkipTime = -1.0f;
	float m_tickCooldown = 0.0f;
	int m_lastTickValue = -1;
	bool m_isLocked = false;
	bool m_isStamped = false;
	bool m_isDecided = false;
	float m_exitTimer = 0.0f;
	Vector3 m_focus = Vector3::Zero;
	bool m_hasFocus = false;
	Vector3 m_cameraPosition = Vector3::Zero;
	float m_baseViewAngle = 0.0f;
	float m_cameraKick = 0.0f;
};
