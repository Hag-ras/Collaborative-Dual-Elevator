/**
 * dispatcher.h — Task Allocation Algorithm (Master Only)
 */

#ifndef DISPATCHER_H
#define DISPATCHER_H

#include "system_defs.h"

/**
 * @brief  Initialise the dispatcher with pointers to both elevator states.
 */
void Dispatcher_Init(ElevatorState_t *elevA, ElevatorState_t *elevB);

/**
 * @brief  Register a new hallway call.
 * @param  floor  0–3
 * @param  dir    DIR_UP or DIR_DOWN
 */
void Dispatcher_RegisterHallCall(uint8 floor, uint8 dir);

/**
 * @brief  Run the dispatcher algorithm.
 *         Evaluates all pending hall calls and assigns them to the
 *         optimal elevator using the 5-priority rule set.
 *         Should be called every SPI exchange cycle (50ms).
 */
void Dispatcher_Run(void);

/**
 * @brief  Get the pending request mask that was assigned to Elevator B.
 *         The Master sends this to the Slave via SPI.
 * @return Bitmask of floors assigned to Elevator B.
 */
uint8 Dispatcher_GetSlaveAssignments(void);

#endif /* DISPATCHER_H */
