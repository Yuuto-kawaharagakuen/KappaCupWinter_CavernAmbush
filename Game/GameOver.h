#pragma once

class Fade;

class GameOver : public IGameObject
{
public:
	GameOver();
	~GameOver();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;

private:
	static const int DUST_NUM = 40;

	struct Dust
	{
		SpriteRender sprite;
		Vector3 position = Vector3::Zero;
		float speed = 0.0f;
		float size = 1.0f;
		float alpha = 1.0f;
		float phase = 0.0f;
	};

	void InitDust(Dust& dust, bool isRandomHeight);
	void UpdateDust(float deltaTime);
	void InitCamera();
	void UpdateCamera();
	void UpdateOverlay();
	void UpdateIntro();
	void UpdateMenu(float deltaTime);
	void UpdateExit();

	Fade* m_fade = nullptr;
	SpriteRender m_flash;
	SpriteRender m_grade;
	SpriteRender m_vignette;
	SpriteRender m_titleLine;
	SpriteRender m_menuBar;
	FontRender m_titleText;
	FontRender m_stageText;
	FontRender m_tipLabel;
	FontRender m_tipText;
	FontRender m_menuText;
	Dust m_dusts[DUST_NUM];
	float m_timer = 0.0f;
	float m_selectPop = 0.0f;
	bool m_isDecided = false;
	Vector3 m_cameraPosition = Vector3::Zero;
	Vector3 m_cameraForward = Vector3::AxisZ;
	float m_baseViewAngle = 0.0f;
};
