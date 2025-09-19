#include "stdafx.h"
#include "Game.h"
#include "Ground.h"
#include "Slot.h"
#include "GameCamera.h"
#include "Random.h"
#include "GameOver.h"

Game::Game()
{
	//各クラスを呼び出す
	m_ground = NewGO<Ground>(0, "ground");
	m_slot = NewGO<Slot>(0,"slot");

	m_gamecamera = NewGO<GameCamera>(0, "gamecamera");
	
	m_random = NewGO<Random>(0, "random");
	m_random = FindGO<Random>("random");

}

Game::~Game()
{
	DeleteGO(m_ground);
	DeleteGO(m_random);
	DeleteGO(m_gamecamera);
	DeleteGO(m_slot);
}

void Game::Update()
{
	
}

void Game::Render(RenderContext& rc)
{
	wchar_t positionText[128];
	swprintf(positionText, 128, L"残り回転数:%d", m_random->numberReel);

	m_reelRender.SetText(positionText);
	m_reelRender.SetPosition({ -950.0f,480.0f,100.0f });
	m_reelRender.SetScale(1.5f);
	m_reelRender.SetColor(g_vec4Yellow);
	m_reelRender.Draw(rc);
}


	