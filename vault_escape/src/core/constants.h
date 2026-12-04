#pragma once

const int INF_DIST = 1000000000;
const int NONE = -1;

const int ST_NEUTRAL = 0;
const int ST_CURRENT = 1;
const int ST_FRONTIER = 2;
const int ST_VISITED = 3;
const int ST_ACCEPTED = 4;
const int ST_REJECTED = 5;
const int ST_SELECTED = 6;
const int ST_DIM = 7;

const int MARK_NONE = 0;
const int MARK_CHECK = 1;
const int MARK_CROSS = 2;
const int MARK_STAR = 3;

const int PB_TEXT = 0;
const int PB_TABLE = 1;
const int PB_CHIPS = 2;
const int PB_LOG = 3;

const int ACT_NONE = 0;
const int ACT_BACKTRACK = 1;
const int ACT_RELAX = 2;
const int ACT_NO_CHANGE = 3;
const int ACT_ACCEPT = 4;
const int ACT_REJECT = 5;
const int ACT_SUBMIT = 6;
const int ACT_CONFIRM = 7;
const int ACT_CREW_A = 8;
const int ACT_CREW_B = 9;
const int ACT_CONFLICT = 10;
const int ACT_IMPOSSIBLE = 11;
const int ACT_NO_MORE_PATHS = 12;
const int ACT_UNDO = 13;
const int ACT_CLEAR = 14;
const int ACT_NEXT_ROUND = 15;
const int ACT_OPTION_0 = 20;
const int ACT_OPTION_1 = 21;
const int ACT_OPTION_2 = 22;
const int ACT_OPTION_3 = 23;
const int ACT_TAB_LIST = 40;
const int ACT_TAB_MATRIX = 41;
const int ACT_TAB_EDGES = 42;

const int STATE_PLAYING = 0;
const int STATE_CLEARED = 1;
const int STATE_FAILED = 2;

const int LEVEL_COUNT = 10;
