#pragma once
using namespace std;

class Player;
class Stage;
class PlayerUI;
class Fade;
class GameFlow;
class EffectManager;
class Boss;
class Soldier;

class Game : public IGameObject
{
public:
	Game();
	~Game();
	bool Start();
	void Update();
	void Render(RenderContext& rc);

	void StartStageMove(bool isBack);

	float GetClearTime() const
	{
		return m_clearTime;
	}

private:
	enum EnTransition
	{
		enTransition_None,
		enTransition_Next,
		enTransition_Back,
	};

	struct SpawnedSoldier
	{
		Soldier* soldier = nullptr;
		int index = 0;
		bool isRecorded = false;
		bool isCaptain = false;
	};

	void UpdateGameOver();
	void UpdateTransition();
	void UpdateExit();
	void UpdateSoldiers();
	void UpdateObjectives();
	void UpdateBossDoor();
	void StartTransition(EnTransition transition, float fadeTime, const Vector3& color, const wchar_t* caption);
	bool IsNear(const Vector3& position, float radius) const;
	void SpawnSoldiers(float fallbackY);
	void SpawnKey(const Vector3& position);
	void UpdateBgm();
	bool UpdateBossCutscene();
	void StartBossCutscene();
	Vector3 ChooseCutsceneSideEye() const;

	Player* m_player = nullptr;
	SoundSource* m_bgm = nullptr;
	float m_bgmVolume = 0.0f;
	Stage* m_stage = nullptr;
	PlayerUI* m_playerUI = nullptr;
	EffectManager* m_effectManager = nullptr;
	Boss* m_boss = nullptr;
	Fade* m_fade = nullptr;
	GameFlow* m_flow = nullptr;
	std::vector<SpawnedSoldier> m_soldiers;
	bool m_isGameOver = false;
	float m_clearTime = 0.0f;
	EnTransition m_transition = enTransition_None;
	bool m_isExitArmed = true;
	bool m_isBackArmed = true;
	float m_doorMessageTimer = 0.0f;
	bool m_isClearShown = false;
	float m_transitionFadeInTime = 0.8f;
	bool m_isBossCutscene = false;
	bool m_isCutsceneReturning = false;
	float m_cutsceneTimer = 0.0f;
	float m_cutsceneReturnTimer = 0.0f;
	float m_cutsceneShake = 0.0f;
	Vector3 m_cutsceneStartEye = Vector3::Zero;
	Vector3 m_cutsceneStartTarget = Vector3::Zero;
	Vector3 m_cutsceneSideEye = Vector3::Zero;
	Vector3 m_cutsceneEye = Vector3::Zero;
	Vector3 m_cutsceneTarget = Vector3::Zero;
};
