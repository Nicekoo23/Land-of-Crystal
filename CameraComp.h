#pragma once

class CameraComp
{
private:
	sf::View* camView;

public:
	CameraComp(sf::Vector2f center = { 0.f, 0.f }, sf::Vector2f size = { 1920.f, 1080.f });

	[[nodiscard]] sf::View getView() const { return *this->camView; }

	/*
	void updateFromTween(std::string prop, float a, float b, float c, float d)
	{
		if (prop == "Reposition")
		{
			this->function_map["Reposition"](*this, a, b);
		}
		else if (prop == "Resize")
		{
			this->function_map["Resize"](*this, a, b);
		}
		else if (prop == "Recolor")
		{
			this->recolor({ (uint8_t)a, (uint8_t)b, (uint8_t)c, (uint8_t)d });
		}
	};
	*/

	void setCamPos(sf::Vector2f newPos);
	void offsetCamPos(sf::Vector2f offset);

};

