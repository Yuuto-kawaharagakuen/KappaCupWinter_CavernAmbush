#pragma once

class Stage;

class CaptureScene : public IGameObject
{
public:
	static bool IsRequested();
	static std::wstring GetSubject();

	CaptureScene();
	~CaptureScene();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;

private:
	enum EnClip
	{
		enClip_Idle,
		enClip_Walk,
		enClip_Shoot,
		enClip_Death,
		enClip_Look,
		enClip_Aim,
		enClip_AimWalk,
		enClip_Run,
		enClip_Back,
		enClip_StrafeL,
		enClip_StrafeR,
		enClip_Hit,
		enClip_AimIdle,
		enClip_CrouchAim,
		enClip_Num,
	};
	struct Shot
	{
		EnClip clip;
		float poseTime;
		float angle;
		float distance;
		float eyeHeight;
		float targetHeight;
		std::wstring label;
	};

	struct PathShot
	{
		int frameNum;
		Vector3 eye[2];
		Vector3 target[2];
	};

	bool LoadPathShots();
	void SetPathCamera();
	void UpdatePath();
	void InitSubject();
	void BuildShots();
	void BeginShot();
	void SetCamera(const Shot& shot);
	void UpdateShield();
	bool SaveWindowImage(const std::wstring& path) const;

	Stage* m_stage = nullptr;
	std::wstring m_subject;
	std::wstring m_outputDir;
	ModelRender m_model;
	AnimationClip m_clips[enClip_Num];
	ModelRender m_shield;
	bool m_hasShield = false;
	int m_shieldMountBoneId = -1;
	std::unique_ptr<PointLight> m_fillLight;
	Vector3 m_center = Vector3::Zero;
	std::vector<Shot> m_shots;
	int m_shotIndex = -1;
	int m_phase = 0;
	float m_timer = 0.0f;
	float m_startDelay = 1.5f;
	bool m_isTimed = false;
	std::vector<float> m_timedShots;
	float m_elapsed = 0.0f;
	float m_killTime = 0.0f;
	float m_rocketTime = 0.0f;
	float m_bossBreakTime = 0.0f;
	float m_objectiveKillTime = 0.0f;
	float m_objectiveKeyTime = 0.0f;
	float m_damageHitTime = 0.0f;
	int m_damageHits = 0;
	std::vector<float> m_stageMoveTimes;
	int m_stageMoveIndex = 0;
	std::vector<std::pair<Vector3, Vector3>> m_views;
	bool m_isRocketFlying = false;
	bool m_isPath = false;
	std::vector<PathShot> m_pathShots;
	int m_pathShotIndex = 0;
	int m_pathFrame = 0;
	int m_pathWait = 0;
};
