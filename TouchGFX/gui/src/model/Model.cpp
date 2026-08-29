#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>

#include "FreeRTOS.h"
#include "queue.h"
#include "cmsis_os2.h"

extern osMessageQueueId_t buttonQueueHandle;

Model::Model() : modelListener(0)
{
}

void Model::tick()
{
    uint8_t receivedMsg;
    if (osMessageQueueGet(buttonQueueHandle, &receivedMsg, NULL, 0) == osOK)
    {
        if (receivedMsg == 1)
        {
            if (modelListener != 0)
            {
                modelListener->onGameReset();
            }
        }
    }
}
