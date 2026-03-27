#include "stdafx.h"
#include "CameraComp.h"

CameraComp::CameraComp(sf::Vector2f center, sf::Vector2f size)
{
	this->camView = new sf::View(center, size);
}

void CameraComp::setCamPos(sf::Vector2f newPos)
{
	this->camView->setCenter(newPos);
}

void CameraComp::offsetCamPos(sf::Vector2f offset)
{
	this->camView->move(offset);
}
