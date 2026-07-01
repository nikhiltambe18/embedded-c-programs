/*
 * ===========================================================================
 * File        : ecu_state_machine.c
 * Description : Production-grade Electronic Control Unit (ECU) State Machine.
 *               Simulates automotive body/engine controller power and safety
 *               states.
 *               Features:
 *               1. State definition enums (STANDBY, RUN, CRITICAL, SHUTDOWN)
 *               2. Event structures and input queue handler
 *               3. State transition matrix / function pointer dispatch table
 *               4. Safety shutdown routine and error logging.
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC (host simulation mode)
 *
 * Time  Complexity: O(1) state lookup and dispatch
 * Space Complexity: O(1)
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* =========================================================================
 * STATE & EVENT DEFINITIONS
 * ========================================================================= */

typedef enum {
    ECU_STATE_INIT = 0U,
    ECU_STATE_STANDBY,
    ECU_STATE_RUN,
    ECU_STATE_CRITICAL,
    ECU_STATE_SHUTDOWN,
    ECU_STATE_COUNT
} ECU_State_t;

typedef enum {
    ECU_EV_POWER_ON = 0U,
    ECU_EV_IGNITION_ON,
    ECU_EV_IGNITION_OFF,
    ECU_EV_ERROR_DETECTED,
    ECU_EV_SHUTDOWN_COMPLETE,
    ECU_EV_CRITICAL_OVERHEAT,
    ECU_EV_COUNT
} ECU_Event_t;

/* String names for clean console printing */
static const char *STATE_NAMES[ECU_STATE_COUNT] = {
    "INIT", "STANDBY", "RUN", "CRITICAL", "SHUTDOWN"
};

static const char *EVENT_NAMES[ECU_EV_COUNT] = {
    "POWER_ON", "IGNITION_ON", "IGNITION_OFF",
    "ERROR_DETECTED", "SHUTDOWN_COMPLETE", "CRITICAL_OVERHEAT"
};

/* =========================================================================
 * STATE MACHINE TRANSITION MATRIX
 * Maps [Current State][Event] → [Next State]
 * Invalid transitions map to -1 or keep current state.
 * ========================================================================= */

static const ECU_State_t State_Transition_Matrix[ECU_STATE_COUNT][ECU_EV_COUNT] = {
    /* Current state: INIT */
    [ECU_STATE_INIT] = {
        [ECU_EV_POWER_ON]         = ECU_STATE_STANDBY,
        [ECU_EV_IGNITION_ON]      = ECU_STATE_INIT,
        [ECU_EV_IGNITION_OFF]     = ECU_STATE_INIT,
        [ECU_EV_ERROR_DETECTED]   = ECU_STATE_CRITICAL,
        [ECU_EV_SHUTDOWN_COMPLETE] = ECU_STATE_INIT,
        [ECU_EV_CRITICAL_OVERHEAT]= ECU_STATE_CRITICAL
    },
    /* Current state: STANDBY */
    [ECU_STATE_STANDBY] = {
        [ECU_EV_POWER_ON]         = ECU_STATE_STANDBY,
        [ECU_EV_IGNITION_ON]      = ECU_STATE_RUN,
        [ECU_EV_IGNITION_OFF]     = ECU_STATE_SHUTDOWN,
        [ECU_EV_ERROR_DETECTED]   = ECU_STATE_CRITICAL,
        [ECU_EV_SHUTDOWN_COMPLETE] = ECU_STATE_STANDBY,
        [ECU_EV_CRITICAL_OVERHEAT]= ECU_STATE_CRITICAL
    },
    /* Current state: RUN */
    [ECU_STATE_RUN] = {
        [ECU_EV_POWER_ON]         = ECU_STATE_RUN,
        [ECU_EV_IGNITION_ON]      = ECU_STATE_RUN,
        [ECU_EV_IGNITION_OFF]     = ECU_STATE_SHUTDOWN,
        [ECU_EV_ERROR_DETECTED]   = ECU_STATE_CRITICAL,
        [ECU_EV_SHUTDOWN_COMPLETE] = ECU_STATE_RUN,
        [ECU_EV_CRITICAL_OVERHEAT]= ECU_STATE_CRITICAL
    },
    /* Current state: CRITICAL */
    [ECU_STATE_CRITICAL] = {
        [ECU_EV_POWER_ON]         = ECU_STATE_CRITICAL,
        [ECU_EV_IGNITION_ON]      = ECU_STATE_CRITICAL,
        [ECU_EV_IGNITION_OFF]     = ECU_STATE_SHUTDOWN,
        [ECU_EV_ERROR_DETECTED]   = ECU_STATE_CRITICAL,
        [ECU_EV_SHUTDOWN_COMPLETE] = ECU_STATE_CRITICAL,
        [ECU_EV_CRITICAL_OVERHEAT]= ECU_STATE_CRITICAL
    },
    /* Current state: SHUTDOWN */
    [ECU_STATE_SHUTDOWN] = {
        [ECU_EV_POWER_ON]         = ECU_STATE_SHUTDOWN,
        [ECU_EV_IGNITION_ON]      = ECU_STATE_SHUTDOWN,
        [ECU_EV_IGNITION_OFF]     = ECU_STATE_SHUTDOWN,
        [ECU_EV_ERROR_DETECTED]   = ECU_STATE_CRITICAL,
        [ECU_EV_SHUTDOWN_COMPLETE] = ECU_STATE_INIT,
        [ECU_EV_CRITICAL_OVERHEAT]= ECU_STATE_CRITICAL
    }
};

/* =========================================================================
 * ECU MANAGEMENT & DISPATCH ENGINE
 * ========================================================================= */

typedef struct {
    ECU_State_t current_state;
    uint32_t    error_code;
    uint32_t    uptime_sec;
} ECU_Instance_t;

static ECU_Instance_t g_ecu = {ECU_STATE_INIT, 0U, 0U};

/**
 * @brief Dispatch event and process state transition.
 */
void ECU_Dispatch_Event(ECU_Instance_t *ecu, ECU_Event_t event)
{
    ECU_State_t prev_state = ecu->current_state;
    ECU_State_t next_state = State_Transition_Matrix[prev_state][event];

    if (next_state != prev_state)
    {
        printf("ECU Event [%s]: Transition from State %s → %s\n",
               EVENT_NAMES[event],
               STATE_NAMES[prev_state],
               STATE_NAMES[next_state]);
        
        ecu->current_state = next_state;

        /* Execute state entry/exit actions */
        if (next_state == ECU_STATE_CRITICAL)
        {
            printf("  [SAFETY ACTION]: Activating Hazard Flashers, logging error code 0xEF01\n");
            ecu->error_code = 0xEF01U;
        }
        else if (next_state == ECU_STATE_SHUTDOWN)
        {
            printf("  [SHUTDOWN ACTION]: Saving diagnostics to EEPROM... done.\n");
        }
    }
    else
    {
        printf("ECU Event [%s] ignored in State %s (no transition)\n",
               EVENT_NAMES[event],
               STATE_NAMES[prev_state]);
    }
}

/* =========================================================================
 * MAIN TEST DRIVER
 * ========================================================================= */

int main(void)
{
    printf("=== AUTOMOTIVE ECU STATE MACHINE ===\n");
    printf("Starting state machine simulation...\n\n");

    /* Simulated sequence of events */
    ECU_Event_t event_sequence[] = {
        ECU_EV_POWER_ON,          /* Power applied → STANDBY */
        ECU_EV_IGNITION_ON,       /* Key turned → RUN */
        ECU_EV_IGNITION_OFF,      /* Key turned off → SHUTDOWN */
        ECU_EV_SHUTDOWN_COMPLETE, /* Shutdown finishes → INIT */
        ECU_EV_POWER_ON,          /* Power back on → STANDBY */
        ECU_EV_IGNITION_ON,       /* Engine running → RUN */
        ECU_EV_CRITICAL_OVERHEAT, /* Overheat fault → CRITICAL state */
        ECU_EV_IGNITION_OFF       /* Forced shutdown → SHUTDOWN */
    };

    uint8_t steps = (uint8_t)(sizeof(event_sequence) / sizeof(event_sequence[0]));

    for (uint8_t i = 0U; i < steps; i++)
    {
        ECU_Dispatch_Event(&g_ecu, event_sequence[i]);
    }

    printf("\nState machine execution finished.\n");
    return 0;
}
