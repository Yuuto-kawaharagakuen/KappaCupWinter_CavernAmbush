#pragma once

class Player;

class Rocket : public IGameObject
{
public:
	Rocket();
	~Rocket();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;

	void Init(const Vector3& position, const Vector3& direction, int damage);

private:
	void Explode(const Vector3& position, bool isDirectHit);
	void UpdateLight();
	void UpdateFlame();

	ModelRender m_model;
	ForwardModel m_flame;
	Vector4 m_flameColor = Vector4::White;
	PointLight m_light;
	Player* m_player = nullptr;
	Vector3 m_position = Vector3::Zero;
	Vector3 m_direction = Vector3::AxisZ;
	float m_traveled = 0.0f;
	float m_time = 0.0f;
	float m_smokeTimer = 0.0f;
	int m_damage = 0;
	bool m_isDead = false;
};
