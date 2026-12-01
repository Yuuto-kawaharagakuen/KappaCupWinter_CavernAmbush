#pragma once

class Player;

class KeyItem : public IGameObject
{
public:
	KeyItem();
	~KeyItem();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;

	void SetPosition(const Vector3& position)
	{
		m_basePosition = position;
	}
	bool IsTaken() const
	{
		return m_isTaken;
	}

private:
	bool IsPlayerNear() const;

	ModelRender m_model;
	PointLight m_light;
	Player* m_player = nullptr;
	Vector3 m_basePosition = Vector3::Zero;
	float m_timer = 0.0f;
	bool m_isTaken = false;
};
