#include "stdafx.h"
#include "Ground.h"

Ground::Ground()
{
	m_modelRender.Init("Assets/modelData/ground/Slotground.tkm");
	m_slotRender.Init("Assets/modelData/ground/Slot.tkm");
	m_slotRender.SetPosition(10.0f, 0.0f, 0.0f);
}

Ground::~Ground()
{

}

bool Ground::Start()
{
	//スロットの座標を設定する
	m_getPosition.Set(0.0f, 45.0f, 0.0f);

	Rotation();

	m_slotRender.Update();

	return true;
}

void Ground::Rotation()
{
	//スロットの回転を設定する
	rot.SetRotationDegY(180.0f);

	m_slotRender.SetRotation(rot);
}

void Ground::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
	m_slotRender.Draw(rc);
}
