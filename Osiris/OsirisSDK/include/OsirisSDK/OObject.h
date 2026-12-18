#pragma once

#include "defs.h"

/**
 \brief Base OsirisSDK class.

 Objects of this class are tied to the running application. Their deletion can be handled by the
 application.

 */
class OAPI OObject
{
public:
	/**
	 \brief Class constructor.
	 */
	OObject();
	
	/**
	 \brief Class destructor.
	 */
	virtual ~OObject();

	/**
	 \brief Schedule this object for deletion at the end of an application loop.
	 */
	void scheduleDelete();
};
