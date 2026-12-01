#pragma once

class Fade;
class Stage;

class Title : public IGameObject
{
public:
	Title();
	~Title();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;

private:
	static const int DUST_NUM = 48;

	struct Dust
	{
		SpriteRender sprite;
		Vector3 position = Vector3::Zero;
		Vector3 velocity = Vector3::Zero;
		float size = 1.0f;
		float alpha = 1.0f;
		float phase = 0.0f;
	};

	void InitDust(Dust& dust, bool isRandomHeight);
	void UpdateDust(float deltaTime);
	void InitCameraPath();
	Vector3 GetPathPoint(float position) const;
	void UpdateCamera(float deltaTime);
	void UpdateIntro();
	void UpdateStart();

	Fade* m_fade = nullptr;
	Stage* m_stage = nullptr;
	std::vector<Vector3> m_cameraPath;
	float m_pathPosition = 0.0f;
	float m_loopFade = 0.0f;
	bool m_isLooping = false;
	SpriteRender m_tint;
	SpriteRender m_vignette;
	SpriteRender m_glow;
	FontRender m_titleText;
	FontRender m_startText;
	Dust m_dusts[DUST_NUM];
	float m_timer = 0.0f;
	float m_startTimer = 0.0f;
	bool m_isStarting = false;
};
