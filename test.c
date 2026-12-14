#include <assert.h> 
#include <stdio.h> 
#include <string.h> 
#include "cat.h"

int main(void) {
    // --- transitions, first walk (state carries over between asserts) ---
    assert(cat_reset()    == IDLE);
    assert(cat_step(PET)  == HAPPY);     // IDLE -> HAPPY
    assert(cat_step(PET)  == HAPPY);     // HAPPY stays HAPPY
    assert(cat_step(WAIT) == IDLE);      // HAPPY -> IDLE
    assert(cat_step(WAIT) == SAD);       // IDLE -> SAD
    assert(cat_step(WAIT) == SAD);       // SAD stays SAD
    assert(cat_step(PET)  == IDLE);      // SAD -> IDLE
    assert(cat_step(LOUD) == STARTLED);  // IDLE -> STARTLED
    assert(cat_step(LOUD) == STARTLED);  // STARTLED stays STARTLED
    assert(cat_step(PET)  == GRUMPY);    // STARTLED -> GRUMPY
    assert(cat_step(PET)  == GRUMPY);    // GRUMPY stays GRUMPY
    assert(cat_step(WAIT) == IDLE);      // GRUMPY -> IDLE

    // --- second walk: covers the LOUD and WAIT cells the first one missed ---
    assert(cat_reset()    == IDLE);
    assert(cat_step(PET)  == HAPPY);
    assert(cat_step(LOUD) == STARTLED);  // HAPPY -> STARTLED
    assert(cat_step(WAIT) == IDLE);      // STARTLED -> IDLE
    assert(cat_step(WAIT) == SAD);
    assert(cat_step(LOUD) == STARTLED);  // SAD -> STARTLED
    assert(cat_step(PET)  == GRUMPY);
    assert(cat_step(LOUD) == STARTLED);  // GRUMPY -> STARTLED

    // --- invalid events change nothing (cat is STARTLED right now) ---
    assert(cat_step(-1)         == STARTLED);
    assert(cat_step(NUM_EVENTS) == STARTLED);
    assert(cat_step(99)         == STARTLED);

    // --- faces ---
    assert(strcmp(cat_face(IDLE),     ":/")  == 0);
    assert(strcmp(cat_face(HAPPY),    ":D")  == 0);
    assert(strcmp(cat_face(STARTLED), ":o")  == 0);
    assert(strcmp(cat_face(SAD),      ":(")  == 0);
    assert(strcmp(cat_face(GRUMPY),   ">:(") == 0);

    // --- messages ---
    assert(strcmp(cat_message(IDLE),   "Web-Lychee looks out the window.") == 0);
    assert(strcmp(cat_message(GRUMPY), "Web-Lychee hisses and scratches you.") == 0);

    // every state has a non-NULL face and message (catches a missing comma)
    for (int s = 0; s < NUM_STATES; s++) {
        assert(cat_face(s)    != NULL);
        assert(cat_message(s) != NULL);
    }

    // --- invalid states return "?" ---
    assert(strcmp(cat_face(-1),             "?") == 0);
    assert(strcmp(cat_face(NUM_STATES),     "?") == 0);
    assert(strcmp(cat_message(-1),          "?") == 0);
    assert(strcmp(cat_message(NUM_STATES),  "?") == 0);

    printf("all tests passed\n");
    return 0;
}