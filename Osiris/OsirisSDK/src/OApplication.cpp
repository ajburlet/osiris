#include <chrono>
#include <thread>

#include "OsirisSDK/OException.h"
#include "OsirisSDK/OVector.hpp"
#include "OsirisSDK/OTrashBin.h"
#include "OsirisSDK/OChronometer.h"
#include "OsirisSDK/OStats.hpp"
#include "OsirisSDK/OTimeIndex.h"
#include "OsirisSDK/OCamera.h"
#include "OsirisSDK/ORenderingEngine.h"
#include "OsirisSDK/OOpenGL.h"
#include "OsirisSDK/OResourceFactory.h"
#include "OsirisSDK/OGlobalEventSystem.h"

#include "OsirisSDK/OApplication.h"

#ifndef OAPPLICATION_DEFAULT_STATSSAMPLE
#define OAPPLICATION_DEFAULT_STATSSAMPLE	100
#endif

using namespace std;


struct OApplication::Impl {
	Impl(uint32_t aTargetFPS, uint32_t aSimulationStep_us) :
		targetFPS(aTargetFPS),
		simulationStep_us(aSimulationStep_us),
		fpsStats(OAPPLICATION_DEFAULT_STATSSAMPLE),
		idleTimeStats(OAPPLICATION_DEFAULT_STATSSAMPLE),
		renderTimeStats(OAPPLICATION_DEFAULT_STATSSAMPLE),
		clearColor(0.0f, 0.0f, 0.0f, 0.0f)
	{
	}

	uint32_t		targetFPS;
	uint32_t		simulationStep_us;
	std::unique_ptr<OGraphicsAPI> graphicsAPI;
	std::unique_ptr<ORenderingEngine> engine;
	OResourceFactory resourceFactory;
	OCamera			cam;
	OTrashBin		trashBin;
	OStats<float>		fpsStats;
	OStats<int>		idleTimeStats;
	OStats<int>		renderTimeStats;
	OStats<float>		simulationPerformanceStats;
	OTimeIndex		simulationTimeIndex;
	OTimeIndex		lastRenderTimeIndex;
	float			depthBufferClearValue		= 1.0f;
	OVector4F		clearColor;
};

OApplication* OApplication::_activeInstance = NULL;

OApplication::OApplication(const char* aTitle, int, char **, GraphicsAPI aGraphicsAPI,
			   int aWindowPosX, int aWindowPosY, int aWindowWidth, int aWindowHeight, 
			   int aTargetFPS, int aSimulationStep_us) 
{
	if (_activeInstance != NULL) throw OEx("There is already an OApplication instance created.");
	if (aWindowWidth <= 0 || aWindowHeight <= 0) {
		throw OEx("Window dimensions must be positive.");
	}

	_impl = std::make_unique<Impl>(aTargetFPS, aSimulationStep_us);

	OWindowSystem::Properties windowProperties;
	windowProperties.title = aTitle;
	windowProperties.x = aWindowPosX;
	windowProperties.y = aWindowPosY;
	windowProperties.width = static_cast<uint32_t>(aWindowWidth);
	windowProperties.height = static_cast<uint32_t>(aWindowHeight);
	_windowSystem = OWindowSystem::Create(windowProperties);

	switch (aGraphicsAPI) {
	case GraphicsAPI::OpenGL:
		_impl->graphicsAPI = std::make_unique<OOpenGL>();
		break;
	default:
		throw OEx("Unknow graphics API.");
	}
	_impl->engine = std::make_unique<ORenderingEngine>(*_impl->graphicsAPI);
	if (_windowSystem->getHeight() > 0) {
		_impl->cam.setAspectRatio(
			static_cast<float>(_windowSystem->getWidth()) / _windowSystem->getHeight());
	}

	/* initializing simulation time frame */
	OTimeIndex::init();
	_impl->simulationTimeIndex = OTimeIndex::current();
	_impl->lastRenderTimeIndex = 0;
	_activeInstance = this;
}

OApplication::OApplication(OApplication&& aOther)
	: _windowSystem(std::move(aOther._windowSystem)),
	  _impl(std::move(aOther._impl))
{
	if (_activeInstance == &aOther) _activeInstance = this;
}

OApplication::~OApplication()
{
	if (_activeInstance == this) _activeInstance = nullptr;
}

OApplication& OApplication::operator=(OApplication&& aOther)
{
	if (_activeInstance == this) _activeInstance = nullptr;
	_impl = std::move(aOther._impl);
	_windowSystem = std::move(aOther._windowSystem);
	if (_activeInstance == &aOther) _activeInstance = this;
	return *this;
}

OCamera * OApplication::camera()
{
	return &_impl->cam;
}

int OApplication::windowWidth() const
{
	return static_cast<int>(_windowSystem->getWidth());
}

int OApplication::windowHeight() const
{
	return static_cast<int>(_windowSystem->getHeight());
}

int OApplication::targetFPS() const
{
	return _impl->targetFPS;
}

int OApplication::simulationStep() const
{
	return _impl->simulationStep_us;
}

void OApplication::setTargetFPS(int aTargetFPS)
{
	_impl->targetFPS = aTargetFPS;
}

void OApplication::setSimulationStep(int aSimulationStep)
{
	_impl->simulationStep_us = aSimulationStep;
}

void OApplication::start()
{
	init();
	while (!_windowSystem->shouldClose()) {
		loopIteration();
	}
}

OTrashBin & OApplication::trashBin()
{
	return _impl->trashBin;
}

ORenderingEngine& OApplication::renderingEngine()
{
	return *(_impl->engine);
}

OResourceFactory& OApplication::resourceFactory()
{
	return _impl->resourceFactory;
}

const OStats<float>& OApplication::fpsStats() const
{
	return _impl->fpsStats;
}

const OStats<int>& OApplication::idleTimeStats() const
{
	return _impl->idleTimeStats;
}

const OStats<int>& OApplication::renderTimeStats() const
{
	return _impl->renderTimeStats;
}

const OStats<float>& OApplication::performanceStats() const
{
	return _impl->simulationPerformanceStats;
}

OApplication * OApplication::activeInstance()
{
	return _activeInstance;
}

void OApplication::clearScreen()
{
	_impl->engine->clearDepthBuffer(_impl->depthBufferClearValue);
	_impl->engine->clearRenderTarget(_impl->clearColor);
}

void OApplication::loopIteration()
{
	OChronometer cron;

	/* getting started on the iteration */
	clearScreen();

	/* running the simulation */
	cron.partial();
	int stepCount = 0;
	while ((cron.lastPartialTime() - _impl->simulationTimeIndex).toInt() > static_cast<int>(_impl->simulationStep_us)) {
		_impl->simulationTimeIndex += _impl->simulationStep_us;
		update(_impl->simulationTimeIndex, _impl->simulationStep_us);
		stepCount++;
	}

	/* calculate mean performance indicator */
	if (stepCount > 0) _impl->simulationPerformanceStats.add((float)cron.partial() / stepCount / _impl->simulationStep_us);

	/* limit rendering frequency */
	cron.partial();
	if (_impl->targetFPS > 0) {
		int renderInterval_us = (cron.lastPartialTime() - _impl->lastRenderTimeIndex).toInt();
		int frameInterval_us = 1000000 / _impl->targetFPS;
		if (renderInterval_us < frameInterval_us && _impl->lastRenderTimeIndex > 0) {
			this_thread::sleep_for(chrono::microseconds(frameInterval_us - renderInterval_us));
		}
		_impl->idleTimeStats.add(frameInterval_us - renderInterval_us);
	} else {
		_impl->idleTimeStats.add(0);
	}

	/* calculate FPS and render */
	cron.partial();
	_impl->fpsStats.add(1000000.0f / (cron.lastPartialTime() - _impl->lastRenderTimeIndex).toInt());
	_impl->lastRenderTimeIndex = cron.lastPartialTime();

	render();
	_impl->engine->flush();
	_impl->engine->waitUntilCompleted();
	_impl->engine->trashBin().clear();
	_windowSystem->onUpdate();
	if (_windowSystem->getHeight() > 0) {
		_impl->cam.setAspectRatio(
			static_cast<float>(_windowSystem->getWidth()) / _windowSystem->getHeight());
	}
	OGlobalEventSystem()->consume();
	
	_impl->renderTimeStats.add(cron.partial());

	/* clear trash bin */
	_impl->trashBin.clear();
}
