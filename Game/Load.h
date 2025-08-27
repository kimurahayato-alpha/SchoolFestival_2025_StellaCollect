#pragma once
class Load : public IGameObject
{
public:
	Load();
	~Load();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;
	void StartLoadIn()
	{
		m_state = enState_LoadIn;
	}
	void StartLoadOut()
	{
		m_state = enState_LoadOut;
	}

	bool IsLoad() const
	{
		return m_state != enState_Idle;
	}
	float GetCurrentAlpha() const
	{
		return m_currentAlpha;
	}

private:
	enum EnState {
		enState_LoadIn,
		enState_LoadOut,
		enState_Idle,
	};
	SpriteRender	m_spriteRender;
	EnState			m_state = enState_Idle;
	float			m_currentAlpha = 1.0f;
};