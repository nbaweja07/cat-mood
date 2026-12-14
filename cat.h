#ifndef CAT_H
#define CAT_H

typedef enum { IDLE, HAPPY, STARTLED, SLEEPY, GRUMPY, NUM_STATES } State;
typedef enum { PET, LOUD, WAIT, NUM_EVENTS } Event;

int         cat_reset(void);            // go back to IDLE, return the state
int         cat_step(int event);        // apply an event, return the new state
const char *cat_face(int state);        // e.g. "=^o^="
const char *cat_message(int state);     // e.g. "The cat's tail swishes."

#endif