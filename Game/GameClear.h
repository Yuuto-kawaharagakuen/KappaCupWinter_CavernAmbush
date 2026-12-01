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

private:
	static const int ROW_NUM = 3;
	static const int SPARK_NUM = 28;
	static const int DUST_NUM = 36;

	struct Row
	{
		FontRender label;
		FontRender value;
		float target = 0.0f;
		int lastShown = -1;
	};

	struct Particle
	{
		SpriteRender sprite;
		Vector3 position = Vector3::Zero;
		Vector3 velocity = Vector3::Zero;
		float size = 1.0f;
		float life = 0.0f;
		float alpha = 1.0f;
		float phase = 0.0f;
	};

	void InitRows();
	void InitDust(Particle& dust, bool isRandomHeight);
	void UpdateTitle(const Vector3& shake);
	void UpdateRows(const Vector3& shake);
	void UpdateRank(const Vector3& shake);
	void UpdateParticles(float deltaTime);
	void SpawnSparks();
	void FormatRowValue(int index, float value, wchar_t* text, size_t size) const;

	Fade* m_fade = nullptr;
	SpriteRender m_background;
	SpriteRender m_vignette;
	SpriteRender m_titleLine;
	SpriteRender m_rankGlow;
	FontRender m_titleText;
	Row m_rows[ROW_NUM];
	FontRender m_rankLabel;
	FontRender m_rankText;
	FontRender m_commentText;
	FontRender m_nextText;
	Particle m_sparks[SPARK_NUM];
	Particle m_dusts[DUST_NUM];
	Vector4 m_rankColor = Vector4::White;
	float m_timer = 0.0f;
	float m_shake = 0.0f;
	float m_tickCooldown = 0.0f;
	bool m_isRankShown = false;
	bool m_isDecided = false;
};
