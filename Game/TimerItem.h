#pragma once

class Player;
class Game;

class TimerItem : public IGameObject
{
public:
	TimerItem();
	~TimerItem();
	void Update();
	void Rotation();
	void Render(RenderContext& rc);
	
	ModelRender m_modelRender;
	Vector3 m_position;
	int m_moveCount;
	Vector3 m_firstPosition;
	Quaternion m_rotation;
	
private:
	Player* m_player;
	Game* m_game;
};

