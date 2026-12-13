#pragma once

class Campfire
{
public:
	void Init(const Vector3& position, float phase);
	void Update(float deltaTime);
	void Draw(RenderContext& rc);

private:
	static const int FLAME_NUM = 3;
	static const int SPARK_NUM = 14;
	static const int SMOKE_NUM = 5;

	struct FlameParam
	{
		float time = 0.0f;
		float seed = 0.0f;
		float emission = 1.0f;
		float pad = 0.0f;
	};

	struct Flame
	{
		ForwardModel model;
		FlameParam param;
	};

	struct Particle
	{
		ForwardModel model;
		Vector4 color = Vector4::White;
		Vector3 position = Vector3::Zero;
		Vector3 velocity = Vector3::Zero;
		float time = 0.0f;
		float life = 1.0f;
		float size = 1.0f;
		float roll = 0.0f;
	};

	void UpdateFlames();
	void UpdateSparks(float deltaTime);
	void UpdateSmokes(float deltaTime);
	void SpawnSpark(Particle& spark);
	void SpawnSmoke(Particle& smoke);

	ModelRender m_logs;
	ForwardModel m_embers;
	Flame m_flames[FLAME_NUM];
	Particle m_sparks[SPARK_NUM];
	Particle m_smokes[SMOKE_NUM];
	PointLight m_light;
	Vector3 m_position = Vector3::Zero;
	float m_time = 0.0f;
	float m_emberEmission = 1.0f;
};