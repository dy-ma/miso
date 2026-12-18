#pragma once
#include <assert.h>
#include <string.h>
#include <time.h>
#include "atkgen.h"
#include "board.h"
#include "engine.h"
#include "move.h"
#include "transp.h"
u64 divPerft(Board* board, u8 depth);
u64 perft(Board* board, u8 depth);
void perftTest(void);
u64 terseDiv(Board* board, u8 depth);