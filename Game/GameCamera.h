#pragma once
class Ground;
class GameCamera : public IGameObject
{
public:
	GameCamera();
	~GameCamera();
	bool Start();
	void Update();

	Ground* m_ground;
	Vector3 m_toCameraPos;
};

