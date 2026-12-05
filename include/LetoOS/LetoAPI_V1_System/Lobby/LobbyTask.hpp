/**
 * @file LobbyTask.hpp
 * @date Jun 11, 2026
 * @author Rakhimov T.
 */

#ifndef INC_LETO_API_V1_LOBBY_LOBBY_TASK_HPP_
#define INC_LETO_API_V1_LOBBY_LOBBY_TASK_HPP_

#include "LetoOSExport.h"

#include <LetoOS/TaskHandler/PriorityTask.hpp>
#include <Time/Timer.hpp>
#include <Data/StaticText.hpp>

#include <LetoAPI_V1/Web/WebConnection.h>

class LETO_OS_EXPORT LobbyTask : public PriorityTask
{
protected:
	bool Do() override;

public:
	LobbyTask(const StaticText32& name, uint32_t period_ms, uint8_t priority);
};

#endif