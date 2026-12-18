#pragma once

#include "defs.h"
#include "OTimeIndex.h"

class OMesh;
class OParameterList;
template <class stateT> class ODoubleBuffer;
class OState;
class OTimeIndex;

/**
  @brief Entity behavior interface.

  This template class serves as a programming interface to define entity behavior. It works with
  both entity attributes and state, but is defined neither, since it receives them as arguments 
  when called. But depends on their data structure. Ideally, behavior objects need have no data,
  relying solely on what is provided by the entities that calls them.

  @tparam OParameterList Class containing the attribute data structure.
  @tparam OState State class, by default uses the OState. 
 */
class OAPI OBehavior {
public:
	/**
	 @brief Entity update method.

	 This is meant to be called by OEntity class objects. By default, it calls the update method on the state
	 object. If you choose to override this method, keep in mind to either do these operations yourself or to 
	 call the OBehavior::update() when appropriate.

	 @param attribute Pointer to entity attributes. 
	 @param state Entity state.
	 @param meshPtr Pointer to entity mesh.
	 @param timeIndex Time index.
	 @param step_us Simulation step in microseconds.
	 */
	virtual void update(OParameterList** attribute, 
			    ODoubleBuffer<OState>* state,
			    OMesh** meshPtr, 
			    const OTimeIndex& timeIndex, 
			    int step_us) = 0;

};