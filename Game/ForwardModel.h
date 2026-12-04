#pragma once

class ForwardModel : public IRenderer
{
public:
	void Init(ModelInitData& initData);
	void SetPosition(const Vector3& position)
	{
		m_position = position;
	}
	void SetRotation(const Quaternion& rotation)
	{
		m_rotation = rotation;
	}
	void SetScale(const Vector3& scale)
	{
		m_scale = scale;
	}
	void Update();
	void Draw(RenderContext& rc);
	void OnForwardRender(RenderContext& rc) override;

private:
	Model m_model;
	Vector3 m_position = Vector3::Zero;
	Quaternion m_rotation = Quaternion::Identity;
	Vector3 m_scale = Vector3::One;
	bool m_isInited = false;
};
