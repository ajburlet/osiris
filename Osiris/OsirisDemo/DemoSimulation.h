#pragma once
#include <OsirisSDK/OSimulation.h>
#include <OsirisSDK/OGlobalEventListener.hpp>
#include <OsirisSDK/OEntity.h>
#include <OsirisSDK/OCameraController.h>
#include <OsirisSDK/OFont.h>
#include <OsirisSDK/OText2D.h>

class DemoSimulation : public OSimulation, public OGlobalEventListener<OKeyEvent>
{
public:
	DemoSimulation(int argc, char **argv);
	~DemoSimulation();

	// Inherited via OSimulation
	virtual void init() override;

	void update(const OTimeIndex& idx, int step_us) override;

	void onEvent(const OKeyEvent& event) override;
private:
	OCameraController _camCtrl;
	OFont* _fontCourier;
	OText2D* _title;
	OText2D* _infoText;
	OText2D* _motionText;
	OText2D* _cameraText;
	OEntity* _table;
	OEntity* _movingPiece;
};
