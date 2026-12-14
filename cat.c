#include "cat.h" 
static State current = IDLE;

static const State next_state[NUM_STATES][NUM_EVENTS] = {
    /*             PET      LOUD      WAIT   */
    /* IDLE     */ {HAPPY,  STARTLED, SAD},
    /* HAPPY    */ {HAPPY,  STARTLED, IDLE},
    /* STARTLED */ {GRUMPY, STARTLED, IDLE},
    /* SAD      */ {IDLE,   STARTLED, SAD},
    /* GRUMPY   */ {GRUMPY, STARTLED, IDLE},
};

static const char *faces[NUM_STATES] = {
    ":/",  // IDLE
    ":D",  // HAPPY
    ":o", //Startled
    ":(", //Sad
    ">:(" //Grumpy
};

static const char *messages[NUM_STATES] = {
    "Web-Lychee looks out the window.",
    "Web-Lychee's eyes glisten.",
    "Web-Lychee jumps!", 
    "Web-Lychee looks down at the floor.",
    "Web-Lychee hisses and scratches you."
};

int cat_reset(void) {
    current = IDLE;
    return current; 
}

int cat_step(int event) { 
    if (event < 0 || event >= NUM_EVENTS) {
        return current;                    // ignore invalid events
    }
    current = next_state[current][event];  // look up the new mood
    return current; 
}

const char *cat_face(int state) { 
    if (state < 0 || state >= NUM_STATES) { //check for invalid states
        return "?";
    }
   
    return faces[state];
 }
const char *cat_message(int state) { 
    if (state<0 || state >= NUM_STATES) { //check for invalid state
        return "?";
    }
    return messages[state];
}