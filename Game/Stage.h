#pragma once

class Stage : public IGameObject
{
public:
	Stage();
	~Stage();
	void Load(const char* levelFilePath);
	void Update() override;
	void Render(RenderContext& rc) override;

	const Vector3& GetPlayerStartPosition() const
	{
		return m_playerStartPosition;
	}
	bool IsPlayerStartDiving() const
	{
		return m_isPlayerStartDiving;
	}
	const Vector3& GetExitPosition() const
	{
		return m_exitPosition;
	}
	bool HasExit() const
	{
		return m_hasExit;
	}
	const Vector3& GetBossDoorPosition() const
	{
		return m_bossDoorPosition;
	}
	bool HasBossDoor() const
	{
		return m_hasBossDoor;
	}
	const Vector3& GetBossStartPosition() const
	{
		return m_bossStartPosition;
	}
	bool HasBossStart() const
	{
		return m_hasBossStart;
	}
	const Vector3& GetBackPosition() const
	{
		return m_backPosition;
	}
	bool HasBack() const
	{
		return m_hasBack;
	}
	const std::vector<Vector3>& GetLampPositions() const
	{
		return m_lampPositions;
	}

private:
	struct Lantern
	{
		ModelRender frame;
		ForwardModel glass;
		ModelRender rope;
	};

	struct PropInstance
	{
		Vector3 position = Vector3::Zero;
		Quaternion rotation = Quaternion::Identity;
		Vector3 scale = Vector3::One;
	};

	struct PropGroup
	{
		std::wstring name;
		std::vector<PropInstance> instances;
		ModelRender model;
	};

	struct Campfire
	{
		ForwardModel flames[3];
		std::unique_ptr<PointLight> light;
		Vector3 position = Vector3::Zero;
		float phase = 0.0f;
	};

	struct Vista
	{
		ModelRender floor;
		ModelRender wall;
		std::vector<std::unique_ptr<PointLight>> lights;
		ModelRender gate;
		bool hasGate = false;
		Vector3 mouth = Vector3::Zero;
		BoxCollider barrierColliders[2];
		RigidBody barrierRigidBodies[2];
	};

	void InitVista(const char* levelFilePath);
	void AddCampfire(const Vector3& position);
	void UpdateCampfires(float deltaTime);
	void AddLantern(const Vector3& position);
	static bool IsBoxProp(const wchar_t* name);
	void AddBoxProp(const LevelObjectData& objData);
	void InitPropGroups();
	void InitBarrier(const Vector3& position);
	void InitSky();
	void InitOutdoorModel(const LevelObjectData& objData);
	void AddPointLight(const LevelObjectData& objData);
	void InitLighting();
	void ResetLighting();

	LevelRender m_levelRender;
	ModelRender m_skyModel;
	ModelRender m_outdoorModel;
	Texture m_skyTexture;
	float m_skyLuminance = 1.0f;
	bool m_hasOutdoorModel = false;
	float m_outdoorStartX = 0.0f;
	std::vector<std::unique_ptr<PointLight>> m_pointLights;
	std::vector<std::unique_ptr<Lantern>> m_lanterns;
	std::vector<std::unique_ptr<PropGroup>> m_propGroups;
	std::vector<std::unique_ptr<BoxCollider>> m_propColliders;
	std::vector<std::unique_ptr<RigidBody>> m_propRigidBodies;
	std::vector<Vector3> m_lampPositions;
	float m_lanternEmission = 1.0f;
	std::vector<std::unique_ptr<Campfire>> m_campfires;
	std::unique_ptr<Vista> m_vista;
	float m_campfireEmission = 1.0f;
	BoxCollider m_barrierCollider;
	RigidBody m_barrierRigidBody;
	Vector3 m_playerStartPosition = Vector3::Zero;
	bool m_isPlayerStartDiving = false;
	Vector3 m_exitPosition = Vector3::Zero;
	bool m_hasExit = false;
	Vector3 m_bossDoorPosition = Vector3::Zero;
	bool m_hasBossDoor = false;
	Vector3 m_bossStartPosition = Vector3::Zero;
	bool m_hasBossStart = false;
	Vector3 m_backPosition = Vector3::Zero;
	bool m_hasBack = false;
};
