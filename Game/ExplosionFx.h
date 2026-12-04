#pragma once

class ExplosionFx
{
public:
	void Init();
	void Play(const Vector3& position, float groundY, float scale);
	void Update(float deltaTime);
	void Draw(RenderContext& rc);

private:
	enum EnKind
	{
		enKind_Flash,
		enKind_Fire,
		enKind_Smoke,
	};

	struct Plate
	{
		ForwardModel model;
		Vector4 color = Vector4::White;
		Vector3 tint = Vector3::One;
		Vector3 position = Vector3::Zero;
		Vector3 velocity = Vector3::Zero;
		EnKind kind = enKind_Smoke;
		float baseY = 0.0f;
		float groundY = 0.0f;
		float ceilingY = 0.0f;
		float roll = 0.0f;
		float rollSpeed = 0.0f;
		float sizeStart = 1.0f;
		float sizeEnd = 1.0f;
		float drag = 0.0f;
		float delay = 0.0f;
		float time = 0.0f;
		float life = 1.0f;
		float alpha = 1.0f;
		bool isActive = false;
	};

	static const int FLASH_COUNT = 2;
	static const int FIRE_COUNT = 12;
	static const int SMOKE_COUNT = 30;

	void InitPlate(Plate& plate, const char* tkmPath, const char* fxPath, bool isAdditive);
	Plate& NextPlate(Plate* plates, int count, int& next);
	void SpawnPlate(Plate& plate, EnKind kind, const Vector3& position, const Vector3& velocity, float sizeStart, float sizeEnd, float drag, float delay, float life, float alpha);
	void UpdatePlate(Plate& plate, float deltaTime);
	void UpdateLight(float deltaTime);

	Plate m_flashes[FLASH_COUNT];
	Plate m_fires[FIRE_COUNT];
	Plate m_smokes[SMOKE_COUNT];
	int m_nextFlash = 0;
	int m_nextFire = 0;
	int m_nextSmoke = 0;
	float m_spawnGroundY = 0.0f;
	float m_spawnCeilingY = 0.0f;
	Vector3 m_spawnTint = Vector3::One;
	PointLight m_light;
	Vector3 m_lightPosition = Vector3::Zero;
	float m_lightTime = -1.0f;
	float m_lightScale = 1.0f;
};
