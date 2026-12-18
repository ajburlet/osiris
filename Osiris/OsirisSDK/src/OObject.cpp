#include "OsirisSDK/OApplication.h"
#include "OsirisSDK/OTrashBin.h"

#include "OsirisSDK/OObject.h"

OObject::OObject()
{
}

OObject::~OObject()
{
}

void OObject::scheduleDelete()
{
	OApplication::activeInstance()->trashBin().trash(this);
}
