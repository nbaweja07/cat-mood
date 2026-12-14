#include "cat.h" 
static State current = IDLE;

static const State next_state[NUM_STATES][NUM_EVENTS] = {
    /*             PET      LOUD      WAIT   */
    /* IDLE     */ {HAPPY,  STARTLED, SLEEPY},
    /* HAPPY    */ {HAPPY,  STARTLED, IDLE},
    /* STARTLED */ {GRUMPY, STARTLED, IDLE},
    /* SLEEPY   */ {IDLE,   STARTLED, SLEEPY},
    /* GRUMPY   */ {GRUMPY, STARTLED, IDLE},
};

static const char *faces[NUM_STATES] = {
    "=^.^=",  // IDLE
    "=^o^=",  // HAPPY
    // TODO: STARTLED, SLEEPY, GRUMPY
};

static const char *messages[NUM_STATES] = {
    "The cat watches you calmly.",
    "The cat's tail swishes.",
    // TODO: the rest, in the same order as the enum
};

int cat_reset(void) { /* TODO: set current to IDLE and return it */ }
int cat_step(int event) { /* TODO */ }
const char *cat_face(int state) { /* TODO */ }
const char *cat_message(int state) { /* TODO */ }