#include "stdafx.h"
#include "GameCamera.h"
#include "Ground.h"

GameCamera::GameCamera()
{
	
}

GameCamera::~GameCamera()
{
	
   
}

bool GameCamera::Start()
{
	//注視点から視点までのベクトルを設定。
	m_toCameraPos.Set(0.0f, 50.0f, -90.0f);
	//プレイヤーのインスタンスを探す。
	m_ground = FindGO<Ground>("ground");

	//カメラのニアクリップとファークリップを設定する。
	g_camera3D->SetNear(1.0f);
	g_camera3D->SetFar(15000.0f);

	return true;
}

void GameCamera::Update()
{
	Vector3 targetPos = m_ground->m_getPosition;
	Vector3 cameraPos = targetPos + m_toCameraPos;

	g_camera3D->SetPosition(cameraPos);
	g_camera3D->SetTarget(targetPos);

	g_camera3D->Update();


}



   