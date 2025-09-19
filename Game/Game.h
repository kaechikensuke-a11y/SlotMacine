#pragma once

#include "Level3DRender/LevelRender.h"

class Ground;
class Slot;
class GameCamera;
class Random;

class Game : public IGameObject
{
public:
	Game();
	~Game();

	void Update();
	void Render(RenderContext& rc);

	

	Ground* m_ground;
	Slot* m_slot;
	GameCamera* m_gamecamera;
	Random* m_random;
	FontRender m_reelRender;



};

