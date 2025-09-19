#pragma once
class Ground : public IGameObject
{
public:
	Ground();
	~Ground();

	void Render(RenderContext& rc);
	bool Start();
	void Rotation();

	ModelRender m_modelRender;
	ModelRender m_slotRender;
	Vector3 m_getPosition;
	Quaternion rot;

};

