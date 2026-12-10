#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_7748311896847792196) {
   out_7748311896847792196[0] = delta_x[0] + nom_x[0];
   out_7748311896847792196[1] = delta_x[1] + nom_x[1];
   out_7748311896847792196[2] = delta_x[2] + nom_x[2];
   out_7748311896847792196[3] = delta_x[3] + nom_x[3];
   out_7748311896847792196[4] = delta_x[4] + nom_x[4];
   out_7748311896847792196[5] = delta_x[5] + nom_x[5];
   out_7748311896847792196[6] = delta_x[6] + nom_x[6];
   out_7748311896847792196[7] = delta_x[7] + nom_x[7];
   out_7748311896847792196[8] = delta_x[8] + nom_x[8];
   out_7748311896847792196[9] = delta_x[9] + nom_x[9];
   out_7748311896847792196[10] = delta_x[10] + nom_x[10];
   out_7748311896847792196[11] = delta_x[11] + nom_x[11];
   out_7748311896847792196[12] = delta_x[12] + nom_x[12];
   out_7748311896847792196[13] = delta_x[13] + nom_x[13];
   out_7748311896847792196[14] = delta_x[14] + nom_x[14];
   out_7748311896847792196[15] = delta_x[15] + nom_x[15];
   out_7748311896847792196[16] = delta_x[16] + nom_x[16];
   out_7748311896847792196[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3544918059250942067) {
   out_3544918059250942067[0] = -nom_x[0] + true_x[0];
   out_3544918059250942067[1] = -nom_x[1] + true_x[1];
   out_3544918059250942067[2] = -nom_x[2] + true_x[2];
   out_3544918059250942067[3] = -nom_x[3] + true_x[3];
   out_3544918059250942067[4] = -nom_x[4] + true_x[4];
   out_3544918059250942067[5] = -nom_x[5] + true_x[5];
   out_3544918059250942067[6] = -nom_x[6] + true_x[6];
   out_3544918059250942067[7] = -nom_x[7] + true_x[7];
   out_3544918059250942067[8] = -nom_x[8] + true_x[8];
   out_3544918059250942067[9] = -nom_x[9] + true_x[9];
   out_3544918059250942067[10] = -nom_x[10] + true_x[10];
   out_3544918059250942067[11] = -nom_x[11] + true_x[11];
   out_3544918059250942067[12] = -nom_x[12] + true_x[12];
   out_3544918059250942067[13] = -nom_x[13] + true_x[13];
   out_3544918059250942067[14] = -nom_x[14] + true_x[14];
   out_3544918059250942067[15] = -nom_x[15] + true_x[15];
   out_3544918059250942067[16] = -nom_x[16] + true_x[16];
   out_3544918059250942067[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_27121622400136154) {
   out_27121622400136154[0] = 1.0;
   out_27121622400136154[1] = 0.0;
   out_27121622400136154[2] = 0.0;
   out_27121622400136154[3] = 0.0;
   out_27121622400136154[4] = 0.0;
   out_27121622400136154[5] = 0.0;
   out_27121622400136154[6] = 0.0;
   out_27121622400136154[7] = 0.0;
   out_27121622400136154[8] = 0.0;
   out_27121622400136154[9] = 0.0;
   out_27121622400136154[10] = 0.0;
   out_27121622400136154[11] = 0.0;
   out_27121622400136154[12] = 0.0;
   out_27121622400136154[13] = 0.0;
   out_27121622400136154[14] = 0.0;
   out_27121622400136154[15] = 0.0;
   out_27121622400136154[16] = 0.0;
   out_27121622400136154[17] = 0.0;
   out_27121622400136154[18] = 0.0;
   out_27121622400136154[19] = 1.0;
   out_27121622400136154[20] = 0.0;
   out_27121622400136154[21] = 0.0;
   out_27121622400136154[22] = 0.0;
   out_27121622400136154[23] = 0.0;
   out_27121622400136154[24] = 0.0;
   out_27121622400136154[25] = 0.0;
   out_27121622400136154[26] = 0.0;
   out_27121622400136154[27] = 0.0;
   out_27121622400136154[28] = 0.0;
   out_27121622400136154[29] = 0.0;
   out_27121622400136154[30] = 0.0;
   out_27121622400136154[31] = 0.0;
   out_27121622400136154[32] = 0.0;
   out_27121622400136154[33] = 0.0;
   out_27121622400136154[34] = 0.0;
   out_27121622400136154[35] = 0.0;
   out_27121622400136154[36] = 0.0;
   out_27121622400136154[37] = 0.0;
   out_27121622400136154[38] = 1.0;
   out_27121622400136154[39] = 0.0;
   out_27121622400136154[40] = 0.0;
   out_27121622400136154[41] = 0.0;
   out_27121622400136154[42] = 0.0;
   out_27121622400136154[43] = 0.0;
   out_27121622400136154[44] = 0.0;
   out_27121622400136154[45] = 0.0;
   out_27121622400136154[46] = 0.0;
   out_27121622400136154[47] = 0.0;
   out_27121622400136154[48] = 0.0;
   out_27121622400136154[49] = 0.0;
   out_27121622400136154[50] = 0.0;
   out_27121622400136154[51] = 0.0;
   out_27121622400136154[52] = 0.0;
   out_27121622400136154[53] = 0.0;
   out_27121622400136154[54] = 0.0;
   out_27121622400136154[55] = 0.0;
   out_27121622400136154[56] = 0.0;
   out_27121622400136154[57] = 1.0;
   out_27121622400136154[58] = 0.0;
   out_27121622400136154[59] = 0.0;
   out_27121622400136154[60] = 0.0;
   out_27121622400136154[61] = 0.0;
   out_27121622400136154[62] = 0.0;
   out_27121622400136154[63] = 0.0;
   out_27121622400136154[64] = 0.0;
   out_27121622400136154[65] = 0.0;
   out_27121622400136154[66] = 0.0;
   out_27121622400136154[67] = 0.0;
   out_27121622400136154[68] = 0.0;
   out_27121622400136154[69] = 0.0;
   out_27121622400136154[70] = 0.0;
   out_27121622400136154[71] = 0.0;
   out_27121622400136154[72] = 0.0;
   out_27121622400136154[73] = 0.0;
   out_27121622400136154[74] = 0.0;
   out_27121622400136154[75] = 0.0;
   out_27121622400136154[76] = 1.0;
   out_27121622400136154[77] = 0.0;
   out_27121622400136154[78] = 0.0;
   out_27121622400136154[79] = 0.0;
   out_27121622400136154[80] = 0.0;
   out_27121622400136154[81] = 0.0;
   out_27121622400136154[82] = 0.0;
   out_27121622400136154[83] = 0.0;
   out_27121622400136154[84] = 0.0;
   out_27121622400136154[85] = 0.0;
   out_27121622400136154[86] = 0.0;
   out_27121622400136154[87] = 0.0;
   out_27121622400136154[88] = 0.0;
   out_27121622400136154[89] = 0.0;
   out_27121622400136154[90] = 0.0;
   out_27121622400136154[91] = 0.0;
   out_27121622400136154[92] = 0.0;
   out_27121622400136154[93] = 0.0;
   out_27121622400136154[94] = 0.0;
   out_27121622400136154[95] = 1.0;
   out_27121622400136154[96] = 0.0;
   out_27121622400136154[97] = 0.0;
   out_27121622400136154[98] = 0.0;
   out_27121622400136154[99] = 0.0;
   out_27121622400136154[100] = 0.0;
   out_27121622400136154[101] = 0.0;
   out_27121622400136154[102] = 0.0;
   out_27121622400136154[103] = 0.0;
   out_27121622400136154[104] = 0.0;
   out_27121622400136154[105] = 0.0;
   out_27121622400136154[106] = 0.0;
   out_27121622400136154[107] = 0.0;
   out_27121622400136154[108] = 0.0;
   out_27121622400136154[109] = 0.0;
   out_27121622400136154[110] = 0.0;
   out_27121622400136154[111] = 0.0;
   out_27121622400136154[112] = 0.0;
   out_27121622400136154[113] = 0.0;
   out_27121622400136154[114] = 1.0;
   out_27121622400136154[115] = 0.0;
   out_27121622400136154[116] = 0.0;
   out_27121622400136154[117] = 0.0;
   out_27121622400136154[118] = 0.0;
   out_27121622400136154[119] = 0.0;
   out_27121622400136154[120] = 0.0;
   out_27121622400136154[121] = 0.0;
   out_27121622400136154[122] = 0.0;
   out_27121622400136154[123] = 0.0;
   out_27121622400136154[124] = 0.0;
   out_27121622400136154[125] = 0.0;
   out_27121622400136154[126] = 0.0;
   out_27121622400136154[127] = 0.0;
   out_27121622400136154[128] = 0.0;
   out_27121622400136154[129] = 0.0;
   out_27121622400136154[130] = 0.0;
   out_27121622400136154[131] = 0.0;
   out_27121622400136154[132] = 0.0;
   out_27121622400136154[133] = 1.0;
   out_27121622400136154[134] = 0.0;
   out_27121622400136154[135] = 0.0;
   out_27121622400136154[136] = 0.0;
   out_27121622400136154[137] = 0.0;
   out_27121622400136154[138] = 0.0;
   out_27121622400136154[139] = 0.0;
   out_27121622400136154[140] = 0.0;
   out_27121622400136154[141] = 0.0;
   out_27121622400136154[142] = 0.0;
   out_27121622400136154[143] = 0.0;
   out_27121622400136154[144] = 0.0;
   out_27121622400136154[145] = 0.0;
   out_27121622400136154[146] = 0.0;
   out_27121622400136154[147] = 0.0;
   out_27121622400136154[148] = 0.0;
   out_27121622400136154[149] = 0.0;
   out_27121622400136154[150] = 0.0;
   out_27121622400136154[151] = 0.0;
   out_27121622400136154[152] = 1.0;
   out_27121622400136154[153] = 0.0;
   out_27121622400136154[154] = 0.0;
   out_27121622400136154[155] = 0.0;
   out_27121622400136154[156] = 0.0;
   out_27121622400136154[157] = 0.0;
   out_27121622400136154[158] = 0.0;
   out_27121622400136154[159] = 0.0;
   out_27121622400136154[160] = 0.0;
   out_27121622400136154[161] = 0.0;
   out_27121622400136154[162] = 0.0;
   out_27121622400136154[163] = 0.0;
   out_27121622400136154[164] = 0.0;
   out_27121622400136154[165] = 0.0;
   out_27121622400136154[166] = 0.0;
   out_27121622400136154[167] = 0.0;
   out_27121622400136154[168] = 0.0;
   out_27121622400136154[169] = 0.0;
   out_27121622400136154[170] = 0.0;
   out_27121622400136154[171] = 1.0;
   out_27121622400136154[172] = 0.0;
   out_27121622400136154[173] = 0.0;
   out_27121622400136154[174] = 0.0;
   out_27121622400136154[175] = 0.0;
   out_27121622400136154[176] = 0.0;
   out_27121622400136154[177] = 0.0;
   out_27121622400136154[178] = 0.0;
   out_27121622400136154[179] = 0.0;
   out_27121622400136154[180] = 0.0;
   out_27121622400136154[181] = 0.0;
   out_27121622400136154[182] = 0.0;
   out_27121622400136154[183] = 0.0;
   out_27121622400136154[184] = 0.0;
   out_27121622400136154[185] = 0.0;
   out_27121622400136154[186] = 0.0;
   out_27121622400136154[187] = 0.0;
   out_27121622400136154[188] = 0.0;
   out_27121622400136154[189] = 0.0;
   out_27121622400136154[190] = 1.0;
   out_27121622400136154[191] = 0.0;
   out_27121622400136154[192] = 0.0;
   out_27121622400136154[193] = 0.0;
   out_27121622400136154[194] = 0.0;
   out_27121622400136154[195] = 0.0;
   out_27121622400136154[196] = 0.0;
   out_27121622400136154[197] = 0.0;
   out_27121622400136154[198] = 0.0;
   out_27121622400136154[199] = 0.0;
   out_27121622400136154[200] = 0.0;
   out_27121622400136154[201] = 0.0;
   out_27121622400136154[202] = 0.0;
   out_27121622400136154[203] = 0.0;
   out_27121622400136154[204] = 0.0;
   out_27121622400136154[205] = 0.0;
   out_27121622400136154[206] = 0.0;
   out_27121622400136154[207] = 0.0;
   out_27121622400136154[208] = 0.0;
   out_27121622400136154[209] = 1.0;
   out_27121622400136154[210] = 0.0;
   out_27121622400136154[211] = 0.0;
   out_27121622400136154[212] = 0.0;
   out_27121622400136154[213] = 0.0;
   out_27121622400136154[214] = 0.0;
   out_27121622400136154[215] = 0.0;
   out_27121622400136154[216] = 0.0;
   out_27121622400136154[217] = 0.0;
   out_27121622400136154[218] = 0.0;
   out_27121622400136154[219] = 0.0;
   out_27121622400136154[220] = 0.0;
   out_27121622400136154[221] = 0.0;
   out_27121622400136154[222] = 0.0;
   out_27121622400136154[223] = 0.0;
   out_27121622400136154[224] = 0.0;
   out_27121622400136154[225] = 0.0;
   out_27121622400136154[226] = 0.0;
   out_27121622400136154[227] = 0.0;
   out_27121622400136154[228] = 1.0;
   out_27121622400136154[229] = 0.0;
   out_27121622400136154[230] = 0.0;
   out_27121622400136154[231] = 0.0;
   out_27121622400136154[232] = 0.0;
   out_27121622400136154[233] = 0.0;
   out_27121622400136154[234] = 0.0;
   out_27121622400136154[235] = 0.0;
   out_27121622400136154[236] = 0.0;
   out_27121622400136154[237] = 0.0;
   out_27121622400136154[238] = 0.0;
   out_27121622400136154[239] = 0.0;
   out_27121622400136154[240] = 0.0;
   out_27121622400136154[241] = 0.0;
   out_27121622400136154[242] = 0.0;
   out_27121622400136154[243] = 0.0;
   out_27121622400136154[244] = 0.0;
   out_27121622400136154[245] = 0.0;
   out_27121622400136154[246] = 0.0;
   out_27121622400136154[247] = 1.0;
   out_27121622400136154[248] = 0.0;
   out_27121622400136154[249] = 0.0;
   out_27121622400136154[250] = 0.0;
   out_27121622400136154[251] = 0.0;
   out_27121622400136154[252] = 0.0;
   out_27121622400136154[253] = 0.0;
   out_27121622400136154[254] = 0.0;
   out_27121622400136154[255] = 0.0;
   out_27121622400136154[256] = 0.0;
   out_27121622400136154[257] = 0.0;
   out_27121622400136154[258] = 0.0;
   out_27121622400136154[259] = 0.0;
   out_27121622400136154[260] = 0.0;
   out_27121622400136154[261] = 0.0;
   out_27121622400136154[262] = 0.0;
   out_27121622400136154[263] = 0.0;
   out_27121622400136154[264] = 0.0;
   out_27121622400136154[265] = 0.0;
   out_27121622400136154[266] = 1.0;
   out_27121622400136154[267] = 0.0;
   out_27121622400136154[268] = 0.0;
   out_27121622400136154[269] = 0.0;
   out_27121622400136154[270] = 0.0;
   out_27121622400136154[271] = 0.0;
   out_27121622400136154[272] = 0.0;
   out_27121622400136154[273] = 0.0;
   out_27121622400136154[274] = 0.0;
   out_27121622400136154[275] = 0.0;
   out_27121622400136154[276] = 0.0;
   out_27121622400136154[277] = 0.0;
   out_27121622400136154[278] = 0.0;
   out_27121622400136154[279] = 0.0;
   out_27121622400136154[280] = 0.0;
   out_27121622400136154[281] = 0.0;
   out_27121622400136154[282] = 0.0;
   out_27121622400136154[283] = 0.0;
   out_27121622400136154[284] = 0.0;
   out_27121622400136154[285] = 1.0;
   out_27121622400136154[286] = 0.0;
   out_27121622400136154[287] = 0.0;
   out_27121622400136154[288] = 0.0;
   out_27121622400136154[289] = 0.0;
   out_27121622400136154[290] = 0.0;
   out_27121622400136154[291] = 0.0;
   out_27121622400136154[292] = 0.0;
   out_27121622400136154[293] = 0.0;
   out_27121622400136154[294] = 0.0;
   out_27121622400136154[295] = 0.0;
   out_27121622400136154[296] = 0.0;
   out_27121622400136154[297] = 0.0;
   out_27121622400136154[298] = 0.0;
   out_27121622400136154[299] = 0.0;
   out_27121622400136154[300] = 0.0;
   out_27121622400136154[301] = 0.0;
   out_27121622400136154[302] = 0.0;
   out_27121622400136154[303] = 0.0;
   out_27121622400136154[304] = 1.0;
   out_27121622400136154[305] = 0.0;
   out_27121622400136154[306] = 0.0;
   out_27121622400136154[307] = 0.0;
   out_27121622400136154[308] = 0.0;
   out_27121622400136154[309] = 0.0;
   out_27121622400136154[310] = 0.0;
   out_27121622400136154[311] = 0.0;
   out_27121622400136154[312] = 0.0;
   out_27121622400136154[313] = 0.0;
   out_27121622400136154[314] = 0.0;
   out_27121622400136154[315] = 0.0;
   out_27121622400136154[316] = 0.0;
   out_27121622400136154[317] = 0.0;
   out_27121622400136154[318] = 0.0;
   out_27121622400136154[319] = 0.0;
   out_27121622400136154[320] = 0.0;
   out_27121622400136154[321] = 0.0;
   out_27121622400136154[322] = 0.0;
   out_27121622400136154[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3780155137929925819) {
   out_3780155137929925819[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3780155137929925819[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3780155137929925819[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3780155137929925819[3] = dt*state[12] + state[3];
   out_3780155137929925819[4] = dt*state[13] + state[4];
   out_3780155137929925819[5] = dt*state[14] + state[5];
   out_3780155137929925819[6] = state[6];
   out_3780155137929925819[7] = state[7];
   out_3780155137929925819[8] = state[8];
   out_3780155137929925819[9] = state[9];
   out_3780155137929925819[10] = state[10];
   out_3780155137929925819[11] = state[11];
   out_3780155137929925819[12] = state[12];
   out_3780155137929925819[13] = state[13];
   out_3780155137929925819[14] = state[14];
   out_3780155137929925819[15] = state[15];
   out_3780155137929925819[16] = state[16];
   out_3780155137929925819[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5174982001685976133) {
   out_5174982001685976133[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5174982001685976133[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5174982001685976133[2] = 0;
   out_5174982001685976133[3] = 0;
   out_5174982001685976133[4] = 0;
   out_5174982001685976133[5] = 0;
   out_5174982001685976133[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5174982001685976133[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5174982001685976133[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5174982001685976133[9] = 0;
   out_5174982001685976133[10] = 0;
   out_5174982001685976133[11] = 0;
   out_5174982001685976133[12] = 0;
   out_5174982001685976133[13] = 0;
   out_5174982001685976133[14] = 0;
   out_5174982001685976133[15] = 0;
   out_5174982001685976133[16] = 0;
   out_5174982001685976133[17] = 0;
   out_5174982001685976133[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5174982001685976133[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5174982001685976133[20] = 0;
   out_5174982001685976133[21] = 0;
   out_5174982001685976133[22] = 0;
   out_5174982001685976133[23] = 0;
   out_5174982001685976133[24] = 0;
   out_5174982001685976133[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5174982001685976133[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5174982001685976133[27] = 0;
   out_5174982001685976133[28] = 0;
   out_5174982001685976133[29] = 0;
   out_5174982001685976133[30] = 0;
   out_5174982001685976133[31] = 0;
   out_5174982001685976133[32] = 0;
   out_5174982001685976133[33] = 0;
   out_5174982001685976133[34] = 0;
   out_5174982001685976133[35] = 0;
   out_5174982001685976133[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5174982001685976133[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5174982001685976133[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5174982001685976133[39] = 0;
   out_5174982001685976133[40] = 0;
   out_5174982001685976133[41] = 0;
   out_5174982001685976133[42] = 0;
   out_5174982001685976133[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5174982001685976133[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5174982001685976133[45] = 0;
   out_5174982001685976133[46] = 0;
   out_5174982001685976133[47] = 0;
   out_5174982001685976133[48] = 0;
   out_5174982001685976133[49] = 0;
   out_5174982001685976133[50] = 0;
   out_5174982001685976133[51] = 0;
   out_5174982001685976133[52] = 0;
   out_5174982001685976133[53] = 0;
   out_5174982001685976133[54] = 0;
   out_5174982001685976133[55] = 0;
   out_5174982001685976133[56] = 0;
   out_5174982001685976133[57] = 1;
   out_5174982001685976133[58] = 0;
   out_5174982001685976133[59] = 0;
   out_5174982001685976133[60] = 0;
   out_5174982001685976133[61] = 0;
   out_5174982001685976133[62] = 0;
   out_5174982001685976133[63] = 0;
   out_5174982001685976133[64] = 0;
   out_5174982001685976133[65] = 0;
   out_5174982001685976133[66] = dt;
   out_5174982001685976133[67] = 0;
   out_5174982001685976133[68] = 0;
   out_5174982001685976133[69] = 0;
   out_5174982001685976133[70] = 0;
   out_5174982001685976133[71] = 0;
   out_5174982001685976133[72] = 0;
   out_5174982001685976133[73] = 0;
   out_5174982001685976133[74] = 0;
   out_5174982001685976133[75] = 0;
   out_5174982001685976133[76] = 1;
   out_5174982001685976133[77] = 0;
   out_5174982001685976133[78] = 0;
   out_5174982001685976133[79] = 0;
   out_5174982001685976133[80] = 0;
   out_5174982001685976133[81] = 0;
   out_5174982001685976133[82] = 0;
   out_5174982001685976133[83] = 0;
   out_5174982001685976133[84] = 0;
   out_5174982001685976133[85] = dt;
   out_5174982001685976133[86] = 0;
   out_5174982001685976133[87] = 0;
   out_5174982001685976133[88] = 0;
   out_5174982001685976133[89] = 0;
   out_5174982001685976133[90] = 0;
   out_5174982001685976133[91] = 0;
   out_5174982001685976133[92] = 0;
   out_5174982001685976133[93] = 0;
   out_5174982001685976133[94] = 0;
   out_5174982001685976133[95] = 1;
   out_5174982001685976133[96] = 0;
   out_5174982001685976133[97] = 0;
   out_5174982001685976133[98] = 0;
   out_5174982001685976133[99] = 0;
   out_5174982001685976133[100] = 0;
   out_5174982001685976133[101] = 0;
   out_5174982001685976133[102] = 0;
   out_5174982001685976133[103] = 0;
   out_5174982001685976133[104] = dt;
   out_5174982001685976133[105] = 0;
   out_5174982001685976133[106] = 0;
   out_5174982001685976133[107] = 0;
   out_5174982001685976133[108] = 0;
   out_5174982001685976133[109] = 0;
   out_5174982001685976133[110] = 0;
   out_5174982001685976133[111] = 0;
   out_5174982001685976133[112] = 0;
   out_5174982001685976133[113] = 0;
   out_5174982001685976133[114] = 1;
   out_5174982001685976133[115] = 0;
   out_5174982001685976133[116] = 0;
   out_5174982001685976133[117] = 0;
   out_5174982001685976133[118] = 0;
   out_5174982001685976133[119] = 0;
   out_5174982001685976133[120] = 0;
   out_5174982001685976133[121] = 0;
   out_5174982001685976133[122] = 0;
   out_5174982001685976133[123] = 0;
   out_5174982001685976133[124] = 0;
   out_5174982001685976133[125] = 0;
   out_5174982001685976133[126] = 0;
   out_5174982001685976133[127] = 0;
   out_5174982001685976133[128] = 0;
   out_5174982001685976133[129] = 0;
   out_5174982001685976133[130] = 0;
   out_5174982001685976133[131] = 0;
   out_5174982001685976133[132] = 0;
   out_5174982001685976133[133] = 1;
   out_5174982001685976133[134] = 0;
   out_5174982001685976133[135] = 0;
   out_5174982001685976133[136] = 0;
   out_5174982001685976133[137] = 0;
   out_5174982001685976133[138] = 0;
   out_5174982001685976133[139] = 0;
   out_5174982001685976133[140] = 0;
   out_5174982001685976133[141] = 0;
   out_5174982001685976133[142] = 0;
   out_5174982001685976133[143] = 0;
   out_5174982001685976133[144] = 0;
   out_5174982001685976133[145] = 0;
   out_5174982001685976133[146] = 0;
   out_5174982001685976133[147] = 0;
   out_5174982001685976133[148] = 0;
   out_5174982001685976133[149] = 0;
   out_5174982001685976133[150] = 0;
   out_5174982001685976133[151] = 0;
   out_5174982001685976133[152] = 1;
   out_5174982001685976133[153] = 0;
   out_5174982001685976133[154] = 0;
   out_5174982001685976133[155] = 0;
   out_5174982001685976133[156] = 0;
   out_5174982001685976133[157] = 0;
   out_5174982001685976133[158] = 0;
   out_5174982001685976133[159] = 0;
   out_5174982001685976133[160] = 0;
   out_5174982001685976133[161] = 0;
   out_5174982001685976133[162] = 0;
   out_5174982001685976133[163] = 0;
   out_5174982001685976133[164] = 0;
   out_5174982001685976133[165] = 0;
   out_5174982001685976133[166] = 0;
   out_5174982001685976133[167] = 0;
   out_5174982001685976133[168] = 0;
   out_5174982001685976133[169] = 0;
   out_5174982001685976133[170] = 0;
   out_5174982001685976133[171] = 1;
   out_5174982001685976133[172] = 0;
   out_5174982001685976133[173] = 0;
   out_5174982001685976133[174] = 0;
   out_5174982001685976133[175] = 0;
   out_5174982001685976133[176] = 0;
   out_5174982001685976133[177] = 0;
   out_5174982001685976133[178] = 0;
   out_5174982001685976133[179] = 0;
   out_5174982001685976133[180] = 0;
   out_5174982001685976133[181] = 0;
   out_5174982001685976133[182] = 0;
   out_5174982001685976133[183] = 0;
   out_5174982001685976133[184] = 0;
   out_5174982001685976133[185] = 0;
   out_5174982001685976133[186] = 0;
   out_5174982001685976133[187] = 0;
   out_5174982001685976133[188] = 0;
   out_5174982001685976133[189] = 0;
   out_5174982001685976133[190] = 1;
   out_5174982001685976133[191] = 0;
   out_5174982001685976133[192] = 0;
   out_5174982001685976133[193] = 0;
   out_5174982001685976133[194] = 0;
   out_5174982001685976133[195] = 0;
   out_5174982001685976133[196] = 0;
   out_5174982001685976133[197] = 0;
   out_5174982001685976133[198] = 0;
   out_5174982001685976133[199] = 0;
   out_5174982001685976133[200] = 0;
   out_5174982001685976133[201] = 0;
   out_5174982001685976133[202] = 0;
   out_5174982001685976133[203] = 0;
   out_5174982001685976133[204] = 0;
   out_5174982001685976133[205] = 0;
   out_5174982001685976133[206] = 0;
   out_5174982001685976133[207] = 0;
   out_5174982001685976133[208] = 0;
   out_5174982001685976133[209] = 1;
   out_5174982001685976133[210] = 0;
   out_5174982001685976133[211] = 0;
   out_5174982001685976133[212] = 0;
   out_5174982001685976133[213] = 0;
   out_5174982001685976133[214] = 0;
   out_5174982001685976133[215] = 0;
   out_5174982001685976133[216] = 0;
   out_5174982001685976133[217] = 0;
   out_5174982001685976133[218] = 0;
   out_5174982001685976133[219] = 0;
   out_5174982001685976133[220] = 0;
   out_5174982001685976133[221] = 0;
   out_5174982001685976133[222] = 0;
   out_5174982001685976133[223] = 0;
   out_5174982001685976133[224] = 0;
   out_5174982001685976133[225] = 0;
   out_5174982001685976133[226] = 0;
   out_5174982001685976133[227] = 0;
   out_5174982001685976133[228] = 1;
   out_5174982001685976133[229] = 0;
   out_5174982001685976133[230] = 0;
   out_5174982001685976133[231] = 0;
   out_5174982001685976133[232] = 0;
   out_5174982001685976133[233] = 0;
   out_5174982001685976133[234] = 0;
   out_5174982001685976133[235] = 0;
   out_5174982001685976133[236] = 0;
   out_5174982001685976133[237] = 0;
   out_5174982001685976133[238] = 0;
   out_5174982001685976133[239] = 0;
   out_5174982001685976133[240] = 0;
   out_5174982001685976133[241] = 0;
   out_5174982001685976133[242] = 0;
   out_5174982001685976133[243] = 0;
   out_5174982001685976133[244] = 0;
   out_5174982001685976133[245] = 0;
   out_5174982001685976133[246] = 0;
   out_5174982001685976133[247] = 1;
   out_5174982001685976133[248] = 0;
   out_5174982001685976133[249] = 0;
   out_5174982001685976133[250] = 0;
   out_5174982001685976133[251] = 0;
   out_5174982001685976133[252] = 0;
   out_5174982001685976133[253] = 0;
   out_5174982001685976133[254] = 0;
   out_5174982001685976133[255] = 0;
   out_5174982001685976133[256] = 0;
   out_5174982001685976133[257] = 0;
   out_5174982001685976133[258] = 0;
   out_5174982001685976133[259] = 0;
   out_5174982001685976133[260] = 0;
   out_5174982001685976133[261] = 0;
   out_5174982001685976133[262] = 0;
   out_5174982001685976133[263] = 0;
   out_5174982001685976133[264] = 0;
   out_5174982001685976133[265] = 0;
   out_5174982001685976133[266] = 1;
   out_5174982001685976133[267] = 0;
   out_5174982001685976133[268] = 0;
   out_5174982001685976133[269] = 0;
   out_5174982001685976133[270] = 0;
   out_5174982001685976133[271] = 0;
   out_5174982001685976133[272] = 0;
   out_5174982001685976133[273] = 0;
   out_5174982001685976133[274] = 0;
   out_5174982001685976133[275] = 0;
   out_5174982001685976133[276] = 0;
   out_5174982001685976133[277] = 0;
   out_5174982001685976133[278] = 0;
   out_5174982001685976133[279] = 0;
   out_5174982001685976133[280] = 0;
   out_5174982001685976133[281] = 0;
   out_5174982001685976133[282] = 0;
   out_5174982001685976133[283] = 0;
   out_5174982001685976133[284] = 0;
   out_5174982001685976133[285] = 1;
   out_5174982001685976133[286] = 0;
   out_5174982001685976133[287] = 0;
   out_5174982001685976133[288] = 0;
   out_5174982001685976133[289] = 0;
   out_5174982001685976133[290] = 0;
   out_5174982001685976133[291] = 0;
   out_5174982001685976133[292] = 0;
   out_5174982001685976133[293] = 0;
   out_5174982001685976133[294] = 0;
   out_5174982001685976133[295] = 0;
   out_5174982001685976133[296] = 0;
   out_5174982001685976133[297] = 0;
   out_5174982001685976133[298] = 0;
   out_5174982001685976133[299] = 0;
   out_5174982001685976133[300] = 0;
   out_5174982001685976133[301] = 0;
   out_5174982001685976133[302] = 0;
   out_5174982001685976133[303] = 0;
   out_5174982001685976133[304] = 1;
   out_5174982001685976133[305] = 0;
   out_5174982001685976133[306] = 0;
   out_5174982001685976133[307] = 0;
   out_5174982001685976133[308] = 0;
   out_5174982001685976133[309] = 0;
   out_5174982001685976133[310] = 0;
   out_5174982001685976133[311] = 0;
   out_5174982001685976133[312] = 0;
   out_5174982001685976133[313] = 0;
   out_5174982001685976133[314] = 0;
   out_5174982001685976133[315] = 0;
   out_5174982001685976133[316] = 0;
   out_5174982001685976133[317] = 0;
   out_5174982001685976133[318] = 0;
   out_5174982001685976133[319] = 0;
   out_5174982001685976133[320] = 0;
   out_5174982001685976133[321] = 0;
   out_5174982001685976133[322] = 0;
   out_5174982001685976133[323] = 1;
}
void h_4(double *state, double *unused, double *out_6534905107321677045) {
   out_6534905107321677045[0] = state[6] + state[9];
   out_6534905107321677045[1] = state[7] + state[10];
   out_6534905107321677045[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8985862797513548338) {
   out_8985862797513548338[0] = 0;
   out_8985862797513548338[1] = 0;
   out_8985862797513548338[2] = 0;
   out_8985862797513548338[3] = 0;
   out_8985862797513548338[4] = 0;
   out_8985862797513548338[5] = 0;
   out_8985862797513548338[6] = 1;
   out_8985862797513548338[7] = 0;
   out_8985862797513548338[8] = 0;
   out_8985862797513548338[9] = 1;
   out_8985862797513548338[10] = 0;
   out_8985862797513548338[11] = 0;
   out_8985862797513548338[12] = 0;
   out_8985862797513548338[13] = 0;
   out_8985862797513548338[14] = 0;
   out_8985862797513548338[15] = 0;
   out_8985862797513548338[16] = 0;
   out_8985862797513548338[17] = 0;
   out_8985862797513548338[18] = 0;
   out_8985862797513548338[19] = 0;
   out_8985862797513548338[20] = 0;
   out_8985862797513548338[21] = 0;
   out_8985862797513548338[22] = 0;
   out_8985862797513548338[23] = 0;
   out_8985862797513548338[24] = 0;
   out_8985862797513548338[25] = 1;
   out_8985862797513548338[26] = 0;
   out_8985862797513548338[27] = 0;
   out_8985862797513548338[28] = 1;
   out_8985862797513548338[29] = 0;
   out_8985862797513548338[30] = 0;
   out_8985862797513548338[31] = 0;
   out_8985862797513548338[32] = 0;
   out_8985862797513548338[33] = 0;
   out_8985862797513548338[34] = 0;
   out_8985862797513548338[35] = 0;
   out_8985862797513548338[36] = 0;
   out_8985862797513548338[37] = 0;
   out_8985862797513548338[38] = 0;
   out_8985862797513548338[39] = 0;
   out_8985862797513548338[40] = 0;
   out_8985862797513548338[41] = 0;
   out_8985862797513548338[42] = 0;
   out_8985862797513548338[43] = 0;
   out_8985862797513548338[44] = 1;
   out_8985862797513548338[45] = 0;
   out_8985862797513548338[46] = 0;
   out_8985862797513548338[47] = 1;
   out_8985862797513548338[48] = 0;
   out_8985862797513548338[49] = 0;
   out_8985862797513548338[50] = 0;
   out_8985862797513548338[51] = 0;
   out_8985862797513548338[52] = 0;
   out_8985862797513548338[53] = 0;
}
void h_10(double *state, double *unused, double *out_5548124179011747315) {
   out_5548124179011747315[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5548124179011747315[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5548124179011747315[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2839323059004698048) {
   out_2839323059004698048[0] = 0;
   out_2839323059004698048[1] = 9.8100000000000005*cos(state[1]);
   out_2839323059004698048[2] = 0;
   out_2839323059004698048[3] = 0;
   out_2839323059004698048[4] = -state[8];
   out_2839323059004698048[5] = state[7];
   out_2839323059004698048[6] = 0;
   out_2839323059004698048[7] = state[5];
   out_2839323059004698048[8] = -state[4];
   out_2839323059004698048[9] = 0;
   out_2839323059004698048[10] = 0;
   out_2839323059004698048[11] = 0;
   out_2839323059004698048[12] = 1;
   out_2839323059004698048[13] = 0;
   out_2839323059004698048[14] = 0;
   out_2839323059004698048[15] = 1;
   out_2839323059004698048[16] = 0;
   out_2839323059004698048[17] = 0;
   out_2839323059004698048[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2839323059004698048[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2839323059004698048[20] = 0;
   out_2839323059004698048[21] = state[8];
   out_2839323059004698048[22] = 0;
   out_2839323059004698048[23] = -state[6];
   out_2839323059004698048[24] = -state[5];
   out_2839323059004698048[25] = 0;
   out_2839323059004698048[26] = state[3];
   out_2839323059004698048[27] = 0;
   out_2839323059004698048[28] = 0;
   out_2839323059004698048[29] = 0;
   out_2839323059004698048[30] = 0;
   out_2839323059004698048[31] = 1;
   out_2839323059004698048[32] = 0;
   out_2839323059004698048[33] = 0;
   out_2839323059004698048[34] = 1;
   out_2839323059004698048[35] = 0;
   out_2839323059004698048[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2839323059004698048[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2839323059004698048[38] = 0;
   out_2839323059004698048[39] = -state[7];
   out_2839323059004698048[40] = state[6];
   out_2839323059004698048[41] = 0;
   out_2839323059004698048[42] = state[4];
   out_2839323059004698048[43] = -state[3];
   out_2839323059004698048[44] = 0;
   out_2839323059004698048[45] = 0;
   out_2839323059004698048[46] = 0;
   out_2839323059004698048[47] = 0;
   out_2839323059004698048[48] = 0;
   out_2839323059004698048[49] = 0;
   out_2839323059004698048[50] = 1;
   out_2839323059004698048[51] = 0;
   out_2839323059004698048[52] = 0;
   out_2839323059004698048[53] = 1;
}
void h_13(double *state, double *unused, double *out_4665303683853957329) {
   out_4665303683853957329[0] = state[3];
   out_4665303683853957329[1] = state[4];
   out_4665303683853957329[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6248607450863670477) {
   out_6248607450863670477[0] = 0;
   out_6248607450863670477[1] = 0;
   out_6248607450863670477[2] = 0;
   out_6248607450863670477[3] = 1;
   out_6248607450863670477[4] = 0;
   out_6248607450863670477[5] = 0;
   out_6248607450863670477[6] = 0;
   out_6248607450863670477[7] = 0;
   out_6248607450863670477[8] = 0;
   out_6248607450863670477[9] = 0;
   out_6248607450863670477[10] = 0;
   out_6248607450863670477[11] = 0;
   out_6248607450863670477[12] = 0;
   out_6248607450863670477[13] = 0;
   out_6248607450863670477[14] = 0;
   out_6248607450863670477[15] = 0;
   out_6248607450863670477[16] = 0;
   out_6248607450863670477[17] = 0;
   out_6248607450863670477[18] = 0;
   out_6248607450863670477[19] = 0;
   out_6248607450863670477[20] = 0;
   out_6248607450863670477[21] = 0;
   out_6248607450863670477[22] = 1;
   out_6248607450863670477[23] = 0;
   out_6248607450863670477[24] = 0;
   out_6248607450863670477[25] = 0;
   out_6248607450863670477[26] = 0;
   out_6248607450863670477[27] = 0;
   out_6248607450863670477[28] = 0;
   out_6248607450863670477[29] = 0;
   out_6248607450863670477[30] = 0;
   out_6248607450863670477[31] = 0;
   out_6248607450863670477[32] = 0;
   out_6248607450863670477[33] = 0;
   out_6248607450863670477[34] = 0;
   out_6248607450863670477[35] = 0;
   out_6248607450863670477[36] = 0;
   out_6248607450863670477[37] = 0;
   out_6248607450863670477[38] = 0;
   out_6248607450863670477[39] = 0;
   out_6248607450863670477[40] = 0;
   out_6248607450863670477[41] = 1;
   out_6248607450863670477[42] = 0;
   out_6248607450863670477[43] = 0;
   out_6248607450863670477[44] = 0;
   out_6248607450863670477[45] = 0;
   out_6248607450863670477[46] = 0;
   out_6248607450863670477[47] = 0;
   out_6248607450863670477[48] = 0;
   out_6248607450863670477[49] = 0;
   out_6248607450863670477[50] = 0;
   out_6248607450863670477[51] = 0;
   out_6248607450863670477[52] = 0;
   out_6248607450863670477[53] = 0;
}
void h_14(double *state, double *unused, double *out_611956413152521919) {
   out_611956413152521919[0] = state[6];
   out_611956413152521919[1] = state[7];
   out_611956413152521919[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5497640419856518749) {
   out_5497640419856518749[0] = 0;
   out_5497640419856518749[1] = 0;
   out_5497640419856518749[2] = 0;
   out_5497640419856518749[3] = 0;
   out_5497640419856518749[4] = 0;
   out_5497640419856518749[5] = 0;
   out_5497640419856518749[6] = 1;
   out_5497640419856518749[7] = 0;
   out_5497640419856518749[8] = 0;
   out_5497640419856518749[9] = 0;
   out_5497640419856518749[10] = 0;
   out_5497640419856518749[11] = 0;
   out_5497640419856518749[12] = 0;
   out_5497640419856518749[13] = 0;
   out_5497640419856518749[14] = 0;
   out_5497640419856518749[15] = 0;
   out_5497640419856518749[16] = 0;
   out_5497640419856518749[17] = 0;
   out_5497640419856518749[18] = 0;
   out_5497640419856518749[19] = 0;
   out_5497640419856518749[20] = 0;
   out_5497640419856518749[21] = 0;
   out_5497640419856518749[22] = 0;
   out_5497640419856518749[23] = 0;
   out_5497640419856518749[24] = 0;
   out_5497640419856518749[25] = 1;
   out_5497640419856518749[26] = 0;
   out_5497640419856518749[27] = 0;
   out_5497640419856518749[28] = 0;
   out_5497640419856518749[29] = 0;
   out_5497640419856518749[30] = 0;
   out_5497640419856518749[31] = 0;
   out_5497640419856518749[32] = 0;
   out_5497640419856518749[33] = 0;
   out_5497640419856518749[34] = 0;
   out_5497640419856518749[35] = 0;
   out_5497640419856518749[36] = 0;
   out_5497640419856518749[37] = 0;
   out_5497640419856518749[38] = 0;
   out_5497640419856518749[39] = 0;
   out_5497640419856518749[40] = 0;
   out_5497640419856518749[41] = 0;
   out_5497640419856518749[42] = 0;
   out_5497640419856518749[43] = 0;
   out_5497640419856518749[44] = 1;
   out_5497640419856518749[45] = 0;
   out_5497640419856518749[46] = 0;
   out_5497640419856518749[47] = 0;
   out_5497640419856518749[48] = 0;
   out_5497640419856518749[49] = 0;
   out_5497640419856518749[50] = 0;
   out_5497640419856518749[51] = 0;
   out_5497640419856518749[52] = 0;
   out_5497640419856518749[53] = 0;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_7748311896847792196) {
  err_fun(nom_x, delta_x, out_7748311896847792196);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3544918059250942067) {
  inv_err_fun(nom_x, true_x, out_3544918059250942067);
}
void pose_H_mod_fun(double *state, double *out_27121622400136154) {
  H_mod_fun(state, out_27121622400136154);
}
void pose_f_fun(double *state, double dt, double *out_3780155137929925819) {
  f_fun(state,  dt, out_3780155137929925819);
}
void pose_F_fun(double *state, double dt, double *out_5174982001685976133) {
  F_fun(state,  dt, out_5174982001685976133);
}
void pose_h_4(double *state, double *unused, double *out_6534905107321677045) {
  h_4(state, unused, out_6534905107321677045);
}
void pose_H_4(double *state, double *unused, double *out_8985862797513548338) {
  H_4(state, unused, out_8985862797513548338);
}
void pose_h_10(double *state, double *unused, double *out_5548124179011747315) {
  h_10(state, unused, out_5548124179011747315);
}
void pose_H_10(double *state, double *unused, double *out_2839323059004698048) {
  H_10(state, unused, out_2839323059004698048);
}
void pose_h_13(double *state, double *unused, double *out_4665303683853957329) {
  h_13(state, unused, out_4665303683853957329);
}
void pose_H_13(double *state, double *unused, double *out_6248607450863670477) {
  H_13(state, unused, out_6248607450863670477);
}
void pose_h_14(double *state, double *unused, double *out_611956413152521919) {
  h_14(state, unused, out_611956413152521919);
}
void pose_H_14(double *state, double *unused, double *out_5497640419856518749) {
  H_14(state, unused, out_5497640419856518749);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
