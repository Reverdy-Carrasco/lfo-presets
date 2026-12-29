/* lfo presets: the calls that need the registers by hand. No instruction of the firmware is in this file. */
.text
.align 2

/* The list of LFOs opened, the synth's or the drum's: called over the firmware's own three instructions (the rows moved
 * into R0, the call of the browser's open, the arguments taken off the stack). R5 the rows, R1 the row to open on, R2 the
 * observer, the fourth and fifth argument on the stack. */
.global lfo_presets_open_place
.type lfo_presets_open_place, STT_FUNC
lfo_presets_open_place:
    R0 = R5;
    [--SP] = RETS;
    SP += -20;
    R3 = [SP + 36];
    [SP + 12] = R3;
    R3 = [SP + 40];
    [SP + 16] = R3;
    CALL lfo_presets_open;
    SP += 20;
    RETS = [SP++];
    SP += 20;                           /* the arguments of the firmware's call */
    RTS;
.size lfo_presets_open_place, .-lfo_presets_open_place

/* The observer's functions that are the unit's own: the same function of the unit's observer, on it. */
.type lfo_presets_pass_0, STT_FUNC
lfo_presets_pass_0:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 0];
    JUMP (P1);
.size lfo_presets_pass_0, .-lfo_presets_pass_0
.type lfo_presets_pass_1, STT_FUNC
lfo_presets_pass_1:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 4];
    JUMP (P1);
.size lfo_presets_pass_1, .-lfo_presets_pass_1
.type lfo_presets_pass_2, STT_FUNC
lfo_presets_pass_2:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 8];
    JUMP (P1);
.size lfo_presets_pass_2, .-lfo_presets_pass_2
.type lfo_presets_pass_3, STT_FUNC
lfo_presets_pass_3:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 12];
    JUMP (P1);
.size lfo_presets_pass_3, .-lfo_presets_pass_3
.type lfo_presets_pass_4, STT_FUNC
lfo_presets_pass_4:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 16];
    JUMP (P1);
.size lfo_presets_pass_4, .-lfo_presets_pass_4
.type lfo_presets_pass_5, STT_FUNC
lfo_presets_pass_5:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 20];
    JUMP (P1);
.size lfo_presets_pass_5, .-lfo_presets_pass_5
.type lfo_presets_pass_6, STT_FUNC
lfo_presets_pass_6:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 24];
    JUMP (P1);
.size lfo_presets_pass_6, .-lfo_presets_pass_6
.type lfo_presets_pass_7, STT_FUNC
lfo_presets_pass_7:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 28];
    JUMP (P1);
.size lfo_presets_pass_7, .-lfo_presets_pass_7
.type lfo_presets_pass_8, STT_FUNC
lfo_presets_pass_8:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 32];
    JUMP (P1);
.size lfo_presets_pass_8, .-lfo_presets_pass_8
.type lfo_presets_pass_9, STT_FUNC
lfo_presets_pass_9:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 36];
    JUMP (P1);
.size lfo_presets_pass_9, .-lfo_presets_pass_9
.type lfo_presets_pass_11, STT_FUNC
lfo_presets_pass_11:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 44];
    JUMP (P1);
.size lfo_presets_pass_11, .-lfo_presets_pass_11
.type lfo_presets_pass_12, STT_FUNC
lfo_presets_pass_12:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 48];
    JUMP (P1);
.size lfo_presets_pass_12, .-lfo_presets_pass_12
.type lfo_presets_pass_14, STT_FUNC
lfo_presets_pass_14:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 56];
    JUMP (P1);
.size lfo_presets_pass_14, .-lfo_presets_pass_14
.type lfo_presets_pass_15, STT_FUNC
lfo_presets_pass_15:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 60];
    JUMP (P1);
.size lfo_presets_pass_15, .-lfo_presets_pass_15
.type lfo_presets_pass_16, STT_FUNC
lfo_presets_pass_16:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 64];
    JUMP (P1);
.size lfo_presets_pass_16, .-lfo_presets_pass_16
.type lfo_presets_pass_17, STT_FUNC
lfo_presets_pass_17:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 68];
    JUMP (P1);
.size lfo_presets_pass_17, .-lfo_presets_pass_17
.type lfo_presets_pass_18, STT_FUNC
lfo_presets_pass_18:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 72];
    JUMP (P1);
.size lfo_presets_pass_18, .-lfo_presets_pass_18
.type lfo_presets_pass_19, STT_FUNC
lfo_presets_pass_19:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 76];
    JUMP (P1);
.size lfo_presets_pass_19, .-lfo_presets_pass_19
.type lfo_presets_pass_20, STT_FUNC
lfo_presets_pass_20:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 80];
    JUMP (P1);
.size lfo_presets_pass_20, .-lfo_presets_pass_20
.type lfo_presets_pass_21, STT_FUNC
lfo_presets_pass_21:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 84];
    JUMP (P1);
.size lfo_presets_pass_21, .-lfo_presets_pass_21
.type lfo_presets_pass_22, STT_FUNC
lfo_presets_pass_22:
    P1.H = lfo_presets_real;
    P1.L = lfo_presets_real;
    R0 = [P1];
    P1 = R0;
    P1 = [P1];
    P1 = [P1 + 88];
    JUMP (P1);
.size lfo_presets_pass_22, .-lfo_presets_pass_22

.section .rodata
.balign 4
.global lfo_presets_observer_table
.type lfo_presets_observer_table, STT_OBJECT
lfo_presets_observer_table:
    .long lfo_presets_pass_0
    .long lfo_presets_pass_1
    .long lfo_presets_pass_2
    .long lfo_presets_pass_3
    .long lfo_presets_pass_4
    .long lfo_presets_pass_5
    .long lfo_presets_pass_6
    .long lfo_presets_pass_7
    .long lfo_presets_pass_8
    .long lfo_presets_pass_9
    .long lfo_presets_pick
    .long lfo_presets_pass_11
    .long lfo_presets_pass_12
    .long lfo_presets_delete
    .long lfo_presets_pass_14
    .long lfo_presets_pass_15
    .long lfo_presets_pass_16
    .long lfo_presets_pass_17
    .long lfo_presets_pass_18
    .long lfo_presets_pass_19
    .long lfo_presets_pass_20
    .long lfo_presets_pass_21
    .long lfo_presets_pass_22
.size lfo_presets_observer_table, .-lfo_presets_observer_table

/* The rooms: zeroed data, which the loader fills with the instructions our jumps displace and a jump back. */
.section .bss
.balign 4
.global lfo_presets_key_room
.type lfo_presets_key_room, STT_OBJECT
lfo_presets_key_room:
    .space 16
.size lfo_presets_key_room, .-lfo_presets_key_room
.global lfo_presets_shift_key_room
.type lfo_presets_shift_key_room, STT_OBJECT
lfo_presets_shift_key_room:
    .space 16
.size lfo_presets_shift_key_room, .-lfo_presets_shift_key_room
.global lfo_presets_turn_room
.type lfo_presets_turn_room, STT_OBJECT
lfo_presets_turn_room:
    .space 16
.size lfo_presets_turn_room, .-lfo_presets_turn_room
.global lfo_presets_name_room
.type lfo_presets_name_room, STT_OBJECT
lfo_presets_name_room:
    .space 16
.size lfo_presets_name_room, .-lfo_presets_name_room
