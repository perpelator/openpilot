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
void err_fun(double *nom_x, double *delta_x, double *out_344473380740746178) {
   out_344473380740746178[0] = delta_x[0] + nom_x[0];
   out_344473380740746178[1] = delta_x[1] + nom_x[1];
   out_344473380740746178[2] = delta_x[2] + nom_x[2];
   out_344473380740746178[3] = delta_x[3] + nom_x[3];
   out_344473380740746178[4] = delta_x[4] + nom_x[4];
   out_344473380740746178[5] = delta_x[5] + nom_x[5];
   out_344473380740746178[6] = delta_x[6] + nom_x[6];
   out_344473380740746178[7] = delta_x[7] + nom_x[7];
   out_344473380740746178[8] = delta_x[8] + nom_x[8];
   out_344473380740746178[9] = delta_x[9] + nom_x[9];
   out_344473380740746178[10] = delta_x[10] + nom_x[10];
   out_344473380740746178[11] = delta_x[11] + nom_x[11];
   out_344473380740746178[12] = delta_x[12] + nom_x[12];
   out_344473380740746178[13] = delta_x[13] + nom_x[13];
   out_344473380740746178[14] = delta_x[14] + nom_x[14];
   out_344473380740746178[15] = delta_x[15] + nom_x[15];
   out_344473380740746178[16] = delta_x[16] + nom_x[16];
   out_344473380740746178[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4108434708579598581) {
   out_4108434708579598581[0] = -nom_x[0] + true_x[0];
   out_4108434708579598581[1] = -nom_x[1] + true_x[1];
   out_4108434708579598581[2] = -nom_x[2] + true_x[2];
   out_4108434708579598581[3] = -nom_x[3] + true_x[3];
   out_4108434708579598581[4] = -nom_x[4] + true_x[4];
   out_4108434708579598581[5] = -nom_x[5] + true_x[5];
   out_4108434708579598581[6] = -nom_x[6] + true_x[6];
   out_4108434708579598581[7] = -nom_x[7] + true_x[7];
   out_4108434708579598581[8] = -nom_x[8] + true_x[8];
   out_4108434708579598581[9] = -nom_x[9] + true_x[9];
   out_4108434708579598581[10] = -nom_x[10] + true_x[10];
   out_4108434708579598581[11] = -nom_x[11] + true_x[11];
   out_4108434708579598581[12] = -nom_x[12] + true_x[12];
   out_4108434708579598581[13] = -nom_x[13] + true_x[13];
   out_4108434708579598581[14] = -nom_x[14] + true_x[14];
   out_4108434708579598581[15] = -nom_x[15] + true_x[15];
   out_4108434708579598581[16] = -nom_x[16] + true_x[16];
   out_4108434708579598581[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4164102191359862340) {
   out_4164102191359862340[0] = 1.0;
   out_4164102191359862340[1] = 0.0;
   out_4164102191359862340[2] = 0.0;
   out_4164102191359862340[3] = 0.0;
   out_4164102191359862340[4] = 0.0;
   out_4164102191359862340[5] = 0.0;
   out_4164102191359862340[6] = 0.0;
   out_4164102191359862340[7] = 0.0;
   out_4164102191359862340[8] = 0.0;
   out_4164102191359862340[9] = 0.0;
   out_4164102191359862340[10] = 0.0;
   out_4164102191359862340[11] = 0.0;
   out_4164102191359862340[12] = 0.0;
   out_4164102191359862340[13] = 0.0;
   out_4164102191359862340[14] = 0.0;
   out_4164102191359862340[15] = 0.0;
   out_4164102191359862340[16] = 0.0;
   out_4164102191359862340[17] = 0.0;
   out_4164102191359862340[18] = 0.0;
   out_4164102191359862340[19] = 1.0;
   out_4164102191359862340[20] = 0.0;
   out_4164102191359862340[21] = 0.0;
   out_4164102191359862340[22] = 0.0;
   out_4164102191359862340[23] = 0.0;
   out_4164102191359862340[24] = 0.0;
   out_4164102191359862340[25] = 0.0;
   out_4164102191359862340[26] = 0.0;
   out_4164102191359862340[27] = 0.0;
   out_4164102191359862340[28] = 0.0;
   out_4164102191359862340[29] = 0.0;
   out_4164102191359862340[30] = 0.0;
   out_4164102191359862340[31] = 0.0;
   out_4164102191359862340[32] = 0.0;
   out_4164102191359862340[33] = 0.0;
   out_4164102191359862340[34] = 0.0;
   out_4164102191359862340[35] = 0.0;
   out_4164102191359862340[36] = 0.0;
   out_4164102191359862340[37] = 0.0;
   out_4164102191359862340[38] = 1.0;
   out_4164102191359862340[39] = 0.0;
   out_4164102191359862340[40] = 0.0;
   out_4164102191359862340[41] = 0.0;
   out_4164102191359862340[42] = 0.0;
   out_4164102191359862340[43] = 0.0;
   out_4164102191359862340[44] = 0.0;
   out_4164102191359862340[45] = 0.0;
   out_4164102191359862340[46] = 0.0;
   out_4164102191359862340[47] = 0.0;
   out_4164102191359862340[48] = 0.0;
   out_4164102191359862340[49] = 0.0;
   out_4164102191359862340[50] = 0.0;
   out_4164102191359862340[51] = 0.0;
   out_4164102191359862340[52] = 0.0;
   out_4164102191359862340[53] = 0.0;
   out_4164102191359862340[54] = 0.0;
   out_4164102191359862340[55] = 0.0;
   out_4164102191359862340[56] = 0.0;
   out_4164102191359862340[57] = 1.0;
   out_4164102191359862340[58] = 0.0;
   out_4164102191359862340[59] = 0.0;
   out_4164102191359862340[60] = 0.0;
   out_4164102191359862340[61] = 0.0;
   out_4164102191359862340[62] = 0.0;
   out_4164102191359862340[63] = 0.0;
   out_4164102191359862340[64] = 0.0;
   out_4164102191359862340[65] = 0.0;
   out_4164102191359862340[66] = 0.0;
   out_4164102191359862340[67] = 0.0;
   out_4164102191359862340[68] = 0.0;
   out_4164102191359862340[69] = 0.0;
   out_4164102191359862340[70] = 0.0;
   out_4164102191359862340[71] = 0.0;
   out_4164102191359862340[72] = 0.0;
   out_4164102191359862340[73] = 0.0;
   out_4164102191359862340[74] = 0.0;
   out_4164102191359862340[75] = 0.0;
   out_4164102191359862340[76] = 1.0;
   out_4164102191359862340[77] = 0.0;
   out_4164102191359862340[78] = 0.0;
   out_4164102191359862340[79] = 0.0;
   out_4164102191359862340[80] = 0.0;
   out_4164102191359862340[81] = 0.0;
   out_4164102191359862340[82] = 0.0;
   out_4164102191359862340[83] = 0.0;
   out_4164102191359862340[84] = 0.0;
   out_4164102191359862340[85] = 0.0;
   out_4164102191359862340[86] = 0.0;
   out_4164102191359862340[87] = 0.0;
   out_4164102191359862340[88] = 0.0;
   out_4164102191359862340[89] = 0.0;
   out_4164102191359862340[90] = 0.0;
   out_4164102191359862340[91] = 0.0;
   out_4164102191359862340[92] = 0.0;
   out_4164102191359862340[93] = 0.0;
   out_4164102191359862340[94] = 0.0;
   out_4164102191359862340[95] = 1.0;
   out_4164102191359862340[96] = 0.0;
   out_4164102191359862340[97] = 0.0;
   out_4164102191359862340[98] = 0.0;
   out_4164102191359862340[99] = 0.0;
   out_4164102191359862340[100] = 0.0;
   out_4164102191359862340[101] = 0.0;
   out_4164102191359862340[102] = 0.0;
   out_4164102191359862340[103] = 0.0;
   out_4164102191359862340[104] = 0.0;
   out_4164102191359862340[105] = 0.0;
   out_4164102191359862340[106] = 0.0;
   out_4164102191359862340[107] = 0.0;
   out_4164102191359862340[108] = 0.0;
   out_4164102191359862340[109] = 0.0;
   out_4164102191359862340[110] = 0.0;
   out_4164102191359862340[111] = 0.0;
   out_4164102191359862340[112] = 0.0;
   out_4164102191359862340[113] = 0.0;
   out_4164102191359862340[114] = 1.0;
   out_4164102191359862340[115] = 0.0;
   out_4164102191359862340[116] = 0.0;
   out_4164102191359862340[117] = 0.0;
   out_4164102191359862340[118] = 0.0;
   out_4164102191359862340[119] = 0.0;
   out_4164102191359862340[120] = 0.0;
   out_4164102191359862340[121] = 0.0;
   out_4164102191359862340[122] = 0.0;
   out_4164102191359862340[123] = 0.0;
   out_4164102191359862340[124] = 0.0;
   out_4164102191359862340[125] = 0.0;
   out_4164102191359862340[126] = 0.0;
   out_4164102191359862340[127] = 0.0;
   out_4164102191359862340[128] = 0.0;
   out_4164102191359862340[129] = 0.0;
   out_4164102191359862340[130] = 0.0;
   out_4164102191359862340[131] = 0.0;
   out_4164102191359862340[132] = 0.0;
   out_4164102191359862340[133] = 1.0;
   out_4164102191359862340[134] = 0.0;
   out_4164102191359862340[135] = 0.0;
   out_4164102191359862340[136] = 0.0;
   out_4164102191359862340[137] = 0.0;
   out_4164102191359862340[138] = 0.0;
   out_4164102191359862340[139] = 0.0;
   out_4164102191359862340[140] = 0.0;
   out_4164102191359862340[141] = 0.0;
   out_4164102191359862340[142] = 0.0;
   out_4164102191359862340[143] = 0.0;
   out_4164102191359862340[144] = 0.0;
   out_4164102191359862340[145] = 0.0;
   out_4164102191359862340[146] = 0.0;
   out_4164102191359862340[147] = 0.0;
   out_4164102191359862340[148] = 0.0;
   out_4164102191359862340[149] = 0.0;
   out_4164102191359862340[150] = 0.0;
   out_4164102191359862340[151] = 0.0;
   out_4164102191359862340[152] = 1.0;
   out_4164102191359862340[153] = 0.0;
   out_4164102191359862340[154] = 0.0;
   out_4164102191359862340[155] = 0.0;
   out_4164102191359862340[156] = 0.0;
   out_4164102191359862340[157] = 0.0;
   out_4164102191359862340[158] = 0.0;
   out_4164102191359862340[159] = 0.0;
   out_4164102191359862340[160] = 0.0;
   out_4164102191359862340[161] = 0.0;
   out_4164102191359862340[162] = 0.0;
   out_4164102191359862340[163] = 0.0;
   out_4164102191359862340[164] = 0.0;
   out_4164102191359862340[165] = 0.0;
   out_4164102191359862340[166] = 0.0;
   out_4164102191359862340[167] = 0.0;
   out_4164102191359862340[168] = 0.0;
   out_4164102191359862340[169] = 0.0;
   out_4164102191359862340[170] = 0.0;
   out_4164102191359862340[171] = 1.0;
   out_4164102191359862340[172] = 0.0;
   out_4164102191359862340[173] = 0.0;
   out_4164102191359862340[174] = 0.0;
   out_4164102191359862340[175] = 0.0;
   out_4164102191359862340[176] = 0.0;
   out_4164102191359862340[177] = 0.0;
   out_4164102191359862340[178] = 0.0;
   out_4164102191359862340[179] = 0.0;
   out_4164102191359862340[180] = 0.0;
   out_4164102191359862340[181] = 0.0;
   out_4164102191359862340[182] = 0.0;
   out_4164102191359862340[183] = 0.0;
   out_4164102191359862340[184] = 0.0;
   out_4164102191359862340[185] = 0.0;
   out_4164102191359862340[186] = 0.0;
   out_4164102191359862340[187] = 0.0;
   out_4164102191359862340[188] = 0.0;
   out_4164102191359862340[189] = 0.0;
   out_4164102191359862340[190] = 1.0;
   out_4164102191359862340[191] = 0.0;
   out_4164102191359862340[192] = 0.0;
   out_4164102191359862340[193] = 0.0;
   out_4164102191359862340[194] = 0.0;
   out_4164102191359862340[195] = 0.0;
   out_4164102191359862340[196] = 0.0;
   out_4164102191359862340[197] = 0.0;
   out_4164102191359862340[198] = 0.0;
   out_4164102191359862340[199] = 0.0;
   out_4164102191359862340[200] = 0.0;
   out_4164102191359862340[201] = 0.0;
   out_4164102191359862340[202] = 0.0;
   out_4164102191359862340[203] = 0.0;
   out_4164102191359862340[204] = 0.0;
   out_4164102191359862340[205] = 0.0;
   out_4164102191359862340[206] = 0.0;
   out_4164102191359862340[207] = 0.0;
   out_4164102191359862340[208] = 0.0;
   out_4164102191359862340[209] = 1.0;
   out_4164102191359862340[210] = 0.0;
   out_4164102191359862340[211] = 0.0;
   out_4164102191359862340[212] = 0.0;
   out_4164102191359862340[213] = 0.0;
   out_4164102191359862340[214] = 0.0;
   out_4164102191359862340[215] = 0.0;
   out_4164102191359862340[216] = 0.0;
   out_4164102191359862340[217] = 0.0;
   out_4164102191359862340[218] = 0.0;
   out_4164102191359862340[219] = 0.0;
   out_4164102191359862340[220] = 0.0;
   out_4164102191359862340[221] = 0.0;
   out_4164102191359862340[222] = 0.0;
   out_4164102191359862340[223] = 0.0;
   out_4164102191359862340[224] = 0.0;
   out_4164102191359862340[225] = 0.0;
   out_4164102191359862340[226] = 0.0;
   out_4164102191359862340[227] = 0.0;
   out_4164102191359862340[228] = 1.0;
   out_4164102191359862340[229] = 0.0;
   out_4164102191359862340[230] = 0.0;
   out_4164102191359862340[231] = 0.0;
   out_4164102191359862340[232] = 0.0;
   out_4164102191359862340[233] = 0.0;
   out_4164102191359862340[234] = 0.0;
   out_4164102191359862340[235] = 0.0;
   out_4164102191359862340[236] = 0.0;
   out_4164102191359862340[237] = 0.0;
   out_4164102191359862340[238] = 0.0;
   out_4164102191359862340[239] = 0.0;
   out_4164102191359862340[240] = 0.0;
   out_4164102191359862340[241] = 0.0;
   out_4164102191359862340[242] = 0.0;
   out_4164102191359862340[243] = 0.0;
   out_4164102191359862340[244] = 0.0;
   out_4164102191359862340[245] = 0.0;
   out_4164102191359862340[246] = 0.0;
   out_4164102191359862340[247] = 1.0;
   out_4164102191359862340[248] = 0.0;
   out_4164102191359862340[249] = 0.0;
   out_4164102191359862340[250] = 0.0;
   out_4164102191359862340[251] = 0.0;
   out_4164102191359862340[252] = 0.0;
   out_4164102191359862340[253] = 0.0;
   out_4164102191359862340[254] = 0.0;
   out_4164102191359862340[255] = 0.0;
   out_4164102191359862340[256] = 0.0;
   out_4164102191359862340[257] = 0.0;
   out_4164102191359862340[258] = 0.0;
   out_4164102191359862340[259] = 0.0;
   out_4164102191359862340[260] = 0.0;
   out_4164102191359862340[261] = 0.0;
   out_4164102191359862340[262] = 0.0;
   out_4164102191359862340[263] = 0.0;
   out_4164102191359862340[264] = 0.0;
   out_4164102191359862340[265] = 0.0;
   out_4164102191359862340[266] = 1.0;
   out_4164102191359862340[267] = 0.0;
   out_4164102191359862340[268] = 0.0;
   out_4164102191359862340[269] = 0.0;
   out_4164102191359862340[270] = 0.0;
   out_4164102191359862340[271] = 0.0;
   out_4164102191359862340[272] = 0.0;
   out_4164102191359862340[273] = 0.0;
   out_4164102191359862340[274] = 0.0;
   out_4164102191359862340[275] = 0.0;
   out_4164102191359862340[276] = 0.0;
   out_4164102191359862340[277] = 0.0;
   out_4164102191359862340[278] = 0.0;
   out_4164102191359862340[279] = 0.0;
   out_4164102191359862340[280] = 0.0;
   out_4164102191359862340[281] = 0.0;
   out_4164102191359862340[282] = 0.0;
   out_4164102191359862340[283] = 0.0;
   out_4164102191359862340[284] = 0.0;
   out_4164102191359862340[285] = 1.0;
   out_4164102191359862340[286] = 0.0;
   out_4164102191359862340[287] = 0.0;
   out_4164102191359862340[288] = 0.0;
   out_4164102191359862340[289] = 0.0;
   out_4164102191359862340[290] = 0.0;
   out_4164102191359862340[291] = 0.0;
   out_4164102191359862340[292] = 0.0;
   out_4164102191359862340[293] = 0.0;
   out_4164102191359862340[294] = 0.0;
   out_4164102191359862340[295] = 0.0;
   out_4164102191359862340[296] = 0.0;
   out_4164102191359862340[297] = 0.0;
   out_4164102191359862340[298] = 0.0;
   out_4164102191359862340[299] = 0.0;
   out_4164102191359862340[300] = 0.0;
   out_4164102191359862340[301] = 0.0;
   out_4164102191359862340[302] = 0.0;
   out_4164102191359862340[303] = 0.0;
   out_4164102191359862340[304] = 1.0;
   out_4164102191359862340[305] = 0.0;
   out_4164102191359862340[306] = 0.0;
   out_4164102191359862340[307] = 0.0;
   out_4164102191359862340[308] = 0.0;
   out_4164102191359862340[309] = 0.0;
   out_4164102191359862340[310] = 0.0;
   out_4164102191359862340[311] = 0.0;
   out_4164102191359862340[312] = 0.0;
   out_4164102191359862340[313] = 0.0;
   out_4164102191359862340[314] = 0.0;
   out_4164102191359862340[315] = 0.0;
   out_4164102191359862340[316] = 0.0;
   out_4164102191359862340[317] = 0.0;
   out_4164102191359862340[318] = 0.0;
   out_4164102191359862340[319] = 0.0;
   out_4164102191359862340[320] = 0.0;
   out_4164102191359862340[321] = 0.0;
   out_4164102191359862340[322] = 0.0;
   out_4164102191359862340[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4564284934677531182) {
   out_4564284934677531182[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4564284934677531182[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4564284934677531182[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4564284934677531182[3] = dt*state[12] + state[3];
   out_4564284934677531182[4] = dt*state[13] + state[4];
   out_4564284934677531182[5] = dt*state[14] + state[5];
   out_4564284934677531182[6] = state[6];
   out_4564284934677531182[7] = state[7];
   out_4564284934677531182[8] = state[8];
   out_4564284934677531182[9] = state[9];
   out_4564284934677531182[10] = state[10];
   out_4564284934677531182[11] = state[11];
   out_4564284934677531182[12] = state[12];
   out_4564284934677531182[13] = state[13];
   out_4564284934677531182[14] = state[14];
   out_4564284934677531182[15] = state[15];
   out_4564284934677531182[16] = state[16];
   out_4564284934677531182[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3815959544036495862) {
   out_3815959544036495862[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3815959544036495862[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3815959544036495862[2] = 0;
   out_3815959544036495862[3] = 0;
   out_3815959544036495862[4] = 0;
   out_3815959544036495862[5] = 0;
   out_3815959544036495862[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3815959544036495862[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3815959544036495862[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3815959544036495862[9] = 0;
   out_3815959544036495862[10] = 0;
   out_3815959544036495862[11] = 0;
   out_3815959544036495862[12] = 0;
   out_3815959544036495862[13] = 0;
   out_3815959544036495862[14] = 0;
   out_3815959544036495862[15] = 0;
   out_3815959544036495862[16] = 0;
   out_3815959544036495862[17] = 0;
   out_3815959544036495862[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3815959544036495862[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3815959544036495862[20] = 0;
   out_3815959544036495862[21] = 0;
   out_3815959544036495862[22] = 0;
   out_3815959544036495862[23] = 0;
   out_3815959544036495862[24] = 0;
   out_3815959544036495862[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3815959544036495862[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3815959544036495862[27] = 0;
   out_3815959544036495862[28] = 0;
   out_3815959544036495862[29] = 0;
   out_3815959544036495862[30] = 0;
   out_3815959544036495862[31] = 0;
   out_3815959544036495862[32] = 0;
   out_3815959544036495862[33] = 0;
   out_3815959544036495862[34] = 0;
   out_3815959544036495862[35] = 0;
   out_3815959544036495862[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3815959544036495862[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3815959544036495862[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3815959544036495862[39] = 0;
   out_3815959544036495862[40] = 0;
   out_3815959544036495862[41] = 0;
   out_3815959544036495862[42] = 0;
   out_3815959544036495862[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3815959544036495862[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3815959544036495862[45] = 0;
   out_3815959544036495862[46] = 0;
   out_3815959544036495862[47] = 0;
   out_3815959544036495862[48] = 0;
   out_3815959544036495862[49] = 0;
   out_3815959544036495862[50] = 0;
   out_3815959544036495862[51] = 0;
   out_3815959544036495862[52] = 0;
   out_3815959544036495862[53] = 0;
   out_3815959544036495862[54] = 0;
   out_3815959544036495862[55] = 0;
   out_3815959544036495862[56] = 0;
   out_3815959544036495862[57] = 1;
   out_3815959544036495862[58] = 0;
   out_3815959544036495862[59] = 0;
   out_3815959544036495862[60] = 0;
   out_3815959544036495862[61] = 0;
   out_3815959544036495862[62] = 0;
   out_3815959544036495862[63] = 0;
   out_3815959544036495862[64] = 0;
   out_3815959544036495862[65] = 0;
   out_3815959544036495862[66] = dt;
   out_3815959544036495862[67] = 0;
   out_3815959544036495862[68] = 0;
   out_3815959544036495862[69] = 0;
   out_3815959544036495862[70] = 0;
   out_3815959544036495862[71] = 0;
   out_3815959544036495862[72] = 0;
   out_3815959544036495862[73] = 0;
   out_3815959544036495862[74] = 0;
   out_3815959544036495862[75] = 0;
   out_3815959544036495862[76] = 1;
   out_3815959544036495862[77] = 0;
   out_3815959544036495862[78] = 0;
   out_3815959544036495862[79] = 0;
   out_3815959544036495862[80] = 0;
   out_3815959544036495862[81] = 0;
   out_3815959544036495862[82] = 0;
   out_3815959544036495862[83] = 0;
   out_3815959544036495862[84] = 0;
   out_3815959544036495862[85] = dt;
   out_3815959544036495862[86] = 0;
   out_3815959544036495862[87] = 0;
   out_3815959544036495862[88] = 0;
   out_3815959544036495862[89] = 0;
   out_3815959544036495862[90] = 0;
   out_3815959544036495862[91] = 0;
   out_3815959544036495862[92] = 0;
   out_3815959544036495862[93] = 0;
   out_3815959544036495862[94] = 0;
   out_3815959544036495862[95] = 1;
   out_3815959544036495862[96] = 0;
   out_3815959544036495862[97] = 0;
   out_3815959544036495862[98] = 0;
   out_3815959544036495862[99] = 0;
   out_3815959544036495862[100] = 0;
   out_3815959544036495862[101] = 0;
   out_3815959544036495862[102] = 0;
   out_3815959544036495862[103] = 0;
   out_3815959544036495862[104] = dt;
   out_3815959544036495862[105] = 0;
   out_3815959544036495862[106] = 0;
   out_3815959544036495862[107] = 0;
   out_3815959544036495862[108] = 0;
   out_3815959544036495862[109] = 0;
   out_3815959544036495862[110] = 0;
   out_3815959544036495862[111] = 0;
   out_3815959544036495862[112] = 0;
   out_3815959544036495862[113] = 0;
   out_3815959544036495862[114] = 1;
   out_3815959544036495862[115] = 0;
   out_3815959544036495862[116] = 0;
   out_3815959544036495862[117] = 0;
   out_3815959544036495862[118] = 0;
   out_3815959544036495862[119] = 0;
   out_3815959544036495862[120] = 0;
   out_3815959544036495862[121] = 0;
   out_3815959544036495862[122] = 0;
   out_3815959544036495862[123] = 0;
   out_3815959544036495862[124] = 0;
   out_3815959544036495862[125] = 0;
   out_3815959544036495862[126] = 0;
   out_3815959544036495862[127] = 0;
   out_3815959544036495862[128] = 0;
   out_3815959544036495862[129] = 0;
   out_3815959544036495862[130] = 0;
   out_3815959544036495862[131] = 0;
   out_3815959544036495862[132] = 0;
   out_3815959544036495862[133] = 1;
   out_3815959544036495862[134] = 0;
   out_3815959544036495862[135] = 0;
   out_3815959544036495862[136] = 0;
   out_3815959544036495862[137] = 0;
   out_3815959544036495862[138] = 0;
   out_3815959544036495862[139] = 0;
   out_3815959544036495862[140] = 0;
   out_3815959544036495862[141] = 0;
   out_3815959544036495862[142] = 0;
   out_3815959544036495862[143] = 0;
   out_3815959544036495862[144] = 0;
   out_3815959544036495862[145] = 0;
   out_3815959544036495862[146] = 0;
   out_3815959544036495862[147] = 0;
   out_3815959544036495862[148] = 0;
   out_3815959544036495862[149] = 0;
   out_3815959544036495862[150] = 0;
   out_3815959544036495862[151] = 0;
   out_3815959544036495862[152] = 1;
   out_3815959544036495862[153] = 0;
   out_3815959544036495862[154] = 0;
   out_3815959544036495862[155] = 0;
   out_3815959544036495862[156] = 0;
   out_3815959544036495862[157] = 0;
   out_3815959544036495862[158] = 0;
   out_3815959544036495862[159] = 0;
   out_3815959544036495862[160] = 0;
   out_3815959544036495862[161] = 0;
   out_3815959544036495862[162] = 0;
   out_3815959544036495862[163] = 0;
   out_3815959544036495862[164] = 0;
   out_3815959544036495862[165] = 0;
   out_3815959544036495862[166] = 0;
   out_3815959544036495862[167] = 0;
   out_3815959544036495862[168] = 0;
   out_3815959544036495862[169] = 0;
   out_3815959544036495862[170] = 0;
   out_3815959544036495862[171] = 1;
   out_3815959544036495862[172] = 0;
   out_3815959544036495862[173] = 0;
   out_3815959544036495862[174] = 0;
   out_3815959544036495862[175] = 0;
   out_3815959544036495862[176] = 0;
   out_3815959544036495862[177] = 0;
   out_3815959544036495862[178] = 0;
   out_3815959544036495862[179] = 0;
   out_3815959544036495862[180] = 0;
   out_3815959544036495862[181] = 0;
   out_3815959544036495862[182] = 0;
   out_3815959544036495862[183] = 0;
   out_3815959544036495862[184] = 0;
   out_3815959544036495862[185] = 0;
   out_3815959544036495862[186] = 0;
   out_3815959544036495862[187] = 0;
   out_3815959544036495862[188] = 0;
   out_3815959544036495862[189] = 0;
   out_3815959544036495862[190] = 1;
   out_3815959544036495862[191] = 0;
   out_3815959544036495862[192] = 0;
   out_3815959544036495862[193] = 0;
   out_3815959544036495862[194] = 0;
   out_3815959544036495862[195] = 0;
   out_3815959544036495862[196] = 0;
   out_3815959544036495862[197] = 0;
   out_3815959544036495862[198] = 0;
   out_3815959544036495862[199] = 0;
   out_3815959544036495862[200] = 0;
   out_3815959544036495862[201] = 0;
   out_3815959544036495862[202] = 0;
   out_3815959544036495862[203] = 0;
   out_3815959544036495862[204] = 0;
   out_3815959544036495862[205] = 0;
   out_3815959544036495862[206] = 0;
   out_3815959544036495862[207] = 0;
   out_3815959544036495862[208] = 0;
   out_3815959544036495862[209] = 1;
   out_3815959544036495862[210] = 0;
   out_3815959544036495862[211] = 0;
   out_3815959544036495862[212] = 0;
   out_3815959544036495862[213] = 0;
   out_3815959544036495862[214] = 0;
   out_3815959544036495862[215] = 0;
   out_3815959544036495862[216] = 0;
   out_3815959544036495862[217] = 0;
   out_3815959544036495862[218] = 0;
   out_3815959544036495862[219] = 0;
   out_3815959544036495862[220] = 0;
   out_3815959544036495862[221] = 0;
   out_3815959544036495862[222] = 0;
   out_3815959544036495862[223] = 0;
   out_3815959544036495862[224] = 0;
   out_3815959544036495862[225] = 0;
   out_3815959544036495862[226] = 0;
   out_3815959544036495862[227] = 0;
   out_3815959544036495862[228] = 1;
   out_3815959544036495862[229] = 0;
   out_3815959544036495862[230] = 0;
   out_3815959544036495862[231] = 0;
   out_3815959544036495862[232] = 0;
   out_3815959544036495862[233] = 0;
   out_3815959544036495862[234] = 0;
   out_3815959544036495862[235] = 0;
   out_3815959544036495862[236] = 0;
   out_3815959544036495862[237] = 0;
   out_3815959544036495862[238] = 0;
   out_3815959544036495862[239] = 0;
   out_3815959544036495862[240] = 0;
   out_3815959544036495862[241] = 0;
   out_3815959544036495862[242] = 0;
   out_3815959544036495862[243] = 0;
   out_3815959544036495862[244] = 0;
   out_3815959544036495862[245] = 0;
   out_3815959544036495862[246] = 0;
   out_3815959544036495862[247] = 1;
   out_3815959544036495862[248] = 0;
   out_3815959544036495862[249] = 0;
   out_3815959544036495862[250] = 0;
   out_3815959544036495862[251] = 0;
   out_3815959544036495862[252] = 0;
   out_3815959544036495862[253] = 0;
   out_3815959544036495862[254] = 0;
   out_3815959544036495862[255] = 0;
   out_3815959544036495862[256] = 0;
   out_3815959544036495862[257] = 0;
   out_3815959544036495862[258] = 0;
   out_3815959544036495862[259] = 0;
   out_3815959544036495862[260] = 0;
   out_3815959544036495862[261] = 0;
   out_3815959544036495862[262] = 0;
   out_3815959544036495862[263] = 0;
   out_3815959544036495862[264] = 0;
   out_3815959544036495862[265] = 0;
   out_3815959544036495862[266] = 1;
   out_3815959544036495862[267] = 0;
   out_3815959544036495862[268] = 0;
   out_3815959544036495862[269] = 0;
   out_3815959544036495862[270] = 0;
   out_3815959544036495862[271] = 0;
   out_3815959544036495862[272] = 0;
   out_3815959544036495862[273] = 0;
   out_3815959544036495862[274] = 0;
   out_3815959544036495862[275] = 0;
   out_3815959544036495862[276] = 0;
   out_3815959544036495862[277] = 0;
   out_3815959544036495862[278] = 0;
   out_3815959544036495862[279] = 0;
   out_3815959544036495862[280] = 0;
   out_3815959544036495862[281] = 0;
   out_3815959544036495862[282] = 0;
   out_3815959544036495862[283] = 0;
   out_3815959544036495862[284] = 0;
   out_3815959544036495862[285] = 1;
   out_3815959544036495862[286] = 0;
   out_3815959544036495862[287] = 0;
   out_3815959544036495862[288] = 0;
   out_3815959544036495862[289] = 0;
   out_3815959544036495862[290] = 0;
   out_3815959544036495862[291] = 0;
   out_3815959544036495862[292] = 0;
   out_3815959544036495862[293] = 0;
   out_3815959544036495862[294] = 0;
   out_3815959544036495862[295] = 0;
   out_3815959544036495862[296] = 0;
   out_3815959544036495862[297] = 0;
   out_3815959544036495862[298] = 0;
   out_3815959544036495862[299] = 0;
   out_3815959544036495862[300] = 0;
   out_3815959544036495862[301] = 0;
   out_3815959544036495862[302] = 0;
   out_3815959544036495862[303] = 0;
   out_3815959544036495862[304] = 1;
   out_3815959544036495862[305] = 0;
   out_3815959544036495862[306] = 0;
   out_3815959544036495862[307] = 0;
   out_3815959544036495862[308] = 0;
   out_3815959544036495862[309] = 0;
   out_3815959544036495862[310] = 0;
   out_3815959544036495862[311] = 0;
   out_3815959544036495862[312] = 0;
   out_3815959544036495862[313] = 0;
   out_3815959544036495862[314] = 0;
   out_3815959544036495862[315] = 0;
   out_3815959544036495862[316] = 0;
   out_3815959544036495862[317] = 0;
   out_3815959544036495862[318] = 0;
   out_3815959544036495862[319] = 0;
   out_3815959544036495862[320] = 0;
   out_3815959544036495862[321] = 0;
   out_3815959544036495862[322] = 0;
   out_3815959544036495862[323] = 1;
}
void h_4(double *state, double *unused, double *out_5176619770189279098) {
   out_5176619770189279098[0] = state[6] + state[9];
   out_5176619770189279098[1] = state[7] + state[10];
   out_5176619770189279098[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7506947024006674743) {
   out_7506947024006674743[0] = 0;
   out_7506947024006674743[1] = 0;
   out_7506947024006674743[2] = 0;
   out_7506947024006674743[3] = 0;
   out_7506947024006674743[4] = 0;
   out_7506947024006674743[5] = 0;
   out_7506947024006674743[6] = 1;
   out_7506947024006674743[7] = 0;
   out_7506947024006674743[8] = 0;
   out_7506947024006674743[9] = 1;
   out_7506947024006674743[10] = 0;
   out_7506947024006674743[11] = 0;
   out_7506947024006674743[12] = 0;
   out_7506947024006674743[13] = 0;
   out_7506947024006674743[14] = 0;
   out_7506947024006674743[15] = 0;
   out_7506947024006674743[16] = 0;
   out_7506947024006674743[17] = 0;
   out_7506947024006674743[18] = 0;
   out_7506947024006674743[19] = 0;
   out_7506947024006674743[20] = 0;
   out_7506947024006674743[21] = 0;
   out_7506947024006674743[22] = 0;
   out_7506947024006674743[23] = 0;
   out_7506947024006674743[24] = 0;
   out_7506947024006674743[25] = 1;
   out_7506947024006674743[26] = 0;
   out_7506947024006674743[27] = 0;
   out_7506947024006674743[28] = 1;
   out_7506947024006674743[29] = 0;
   out_7506947024006674743[30] = 0;
   out_7506947024006674743[31] = 0;
   out_7506947024006674743[32] = 0;
   out_7506947024006674743[33] = 0;
   out_7506947024006674743[34] = 0;
   out_7506947024006674743[35] = 0;
   out_7506947024006674743[36] = 0;
   out_7506947024006674743[37] = 0;
   out_7506947024006674743[38] = 0;
   out_7506947024006674743[39] = 0;
   out_7506947024006674743[40] = 0;
   out_7506947024006674743[41] = 0;
   out_7506947024006674743[42] = 0;
   out_7506947024006674743[43] = 0;
   out_7506947024006674743[44] = 1;
   out_7506947024006674743[45] = 0;
   out_7506947024006674743[46] = 0;
   out_7506947024006674743[47] = 1;
   out_7506947024006674743[48] = 0;
   out_7506947024006674743[49] = 0;
   out_7506947024006674743[50] = 0;
   out_7506947024006674743[51] = 0;
   out_7506947024006674743[52] = 0;
   out_7506947024006674743[53] = 0;
}
void h_10(double *state, double *unused, double *out_3938417234778753534) {
   out_3938417234778753534[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3938417234778753534[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3938417234778753534[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6648858649680822648) {
   out_6648858649680822648[0] = 0;
   out_6648858649680822648[1] = 9.8100000000000005*cos(state[1]);
   out_6648858649680822648[2] = 0;
   out_6648858649680822648[3] = 0;
   out_6648858649680822648[4] = -state[8];
   out_6648858649680822648[5] = state[7];
   out_6648858649680822648[6] = 0;
   out_6648858649680822648[7] = state[5];
   out_6648858649680822648[8] = -state[4];
   out_6648858649680822648[9] = 0;
   out_6648858649680822648[10] = 0;
   out_6648858649680822648[11] = 0;
   out_6648858649680822648[12] = 1;
   out_6648858649680822648[13] = 0;
   out_6648858649680822648[14] = 0;
   out_6648858649680822648[15] = 1;
   out_6648858649680822648[16] = 0;
   out_6648858649680822648[17] = 0;
   out_6648858649680822648[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6648858649680822648[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6648858649680822648[20] = 0;
   out_6648858649680822648[21] = state[8];
   out_6648858649680822648[22] = 0;
   out_6648858649680822648[23] = -state[6];
   out_6648858649680822648[24] = -state[5];
   out_6648858649680822648[25] = 0;
   out_6648858649680822648[26] = state[3];
   out_6648858649680822648[27] = 0;
   out_6648858649680822648[28] = 0;
   out_6648858649680822648[29] = 0;
   out_6648858649680822648[30] = 0;
   out_6648858649680822648[31] = 1;
   out_6648858649680822648[32] = 0;
   out_6648858649680822648[33] = 0;
   out_6648858649680822648[34] = 1;
   out_6648858649680822648[35] = 0;
   out_6648858649680822648[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6648858649680822648[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6648858649680822648[38] = 0;
   out_6648858649680822648[39] = -state[7];
   out_6648858649680822648[40] = state[6];
   out_6648858649680822648[41] = 0;
   out_6648858649680822648[42] = state[4];
   out_6648858649680822648[43] = -state[3];
   out_6648858649680822648[44] = 0;
   out_6648858649680822648[45] = 0;
   out_6648858649680822648[46] = 0;
   out_6648858649680822648[47] = 0;
   out_6648858649680822648[48] = 0;
   out_6648858649680822648[49] = 0;
   out_6648858649680822648[50] = 1;
   out_6648858649680822648[51] = 0;
   out_6648858649680822648[52] = 0;
   out_6648858649680822648[53] = 1;
}
void h_13(double *state, double *unused, double *out_4815677438676061855) {
   out_4815677438676061855[0] = state[3];
   out_4815677438676061855[1] = state[4];
   out_4815677438676061855[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3673191560704150719) {
   out_3673191560704150719[0] = 0;
   out_3673191560704150719[1] = 0;
   out_3673191560704150719[2] = 0;
   out_3673191560704150719[3] = 1;
   out_3673191560704150719[4] = 0;
   out_3673191560704150719[5] = 0;
   out_3673191560704150719[6] = 0;
   out_3673191560704150719[7] = 0;
   out_3673191560704150719[8] = 0;
   out_3673191560704150719[9] = 0;
   out_3673191560704150719[10] = 0;
   out_3673191560704150719[11] = 0;
   out_3673191560704150719[12] = 0;
   out_3673191560704150719[13] = 0;
   out_3673191560704150719[14] = 0;
   out_3673191560704150719[15] = 0;
   out_3673191560704150719[16] = 0;
   out_3673191560704150719[17] = 0;
   out_3673191560704150719[18] = 0;
   out_3673191560704150719[19] = 0;
   out_3673191560704150719[20] = 0;
   out_3673191560704150719[21] = 0;
   out_3673191560704150719[22] = 1;
   out_3673191560704150719[23] = 0;
   out_3673191560704150719[24] = 0;
   out_3673191560704150719[25] = 0;
   out_3673191560704150719[26] = 0;
   out_3673191560704150719[27] = 0;
   out_3673191560704150719[28] = 0;
   out_3673191560704150719[29] = 0;
   out_3673191560704150719[30] = 0;
   out_3673191560704150719[31] = 0;
   out_3673191560704150719[32] = 0;
   out_3673191560704150719[33] = 0;
   out_3673191560704150719[34] = 0;
   out_3673191560704150719[35] = 0;
   out_3673191560704150719[36] = 0;
   out_3673191560704150719[37] = 0;
   out_3673191560704150719[38] = 0;
   out_3673191560704150719[39] = 0;
   out_3673191560704150719[40] = 0;
   out_3673191560704150719[41] = 1;
   out_3673191560704150719[42] = 0;
   out_3673191560704150719[43] = 0;
   out_3673191560704150719[44] = 0;
   out_3673191560704150719[45] = 0;
   out_3673191560704150719[46] = 0;
   out_3673191560704150719[47] = 0;
   out_3673191560704150719[48] = 0;
   out_3673191560704150719[49] = 0;
   out_3673191560704150719[50] = 0;
   out_3673191560704150719[51] = 0;
   out_3673191560704150719[52] = 0;
   out_3673191560704150719[53] = 0;
}
void h_14(double *state, double *unused, double *out_3587551776209664356) {
   out_3587551776209664356[0] = state[6];
   out_3587551776209664356[1] = state[7];
   out_3587551776209664356[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4424158591711302447) {
   out_4424158591711302447[0] = 0;
   out_4424158591711302447[1] = 0;
   out_4424158591711302447[2] = 0;
   out_4424158591711302447[3] = 0;
   out_4424158591711302447[4] = 0;
   out_4424158591711302447[5] = 0;
   out_4424158591711302447[6] = 1;
   out_4424158591711302447[7] = 0;
   out_4424158591711302447[8] = 0;
   out_4424158591711302447[9] = 0;
   out_4424158591711302447[10] = 0;
   out_4424158591711302447[11] = 0;
   out_4424158591711302447[12] = 0;
   out_4424158591711302447[13] = 0;
   out_4424158591711302447[14] = 0;
   out_4424158591711302447[15] = 0;
   out_4424158591711302447[16] = 0;
   out_4424158591711302447[17] = 0;
   out_4424158591711302447[18] = 0;
   out_4424158591711302447[19] = 0;
   out_4424158591711302447[20] = 0;
   out_4424158591711302447[21] = 0;
   out_4424158591711302447[22] = 0;
   out_4424158591711302447[23] = 0;
   out_4424158591711302447[24] = 0;
   out_4424158591711302447[25] = 1;
   out_4424158591711302447[26] = 0;
   out_4424158591711302447[27] = 0;
   out_4424158591711302447[28] = 0;
   out_4424158591711302447[29] = 0;
   out_4424158591711302447[30] = 0;
   out_4424158591711302447[31] = 0;
   out_4424158591711302447[32] = 0;
   out_4424158591711302447[33] = 0;
   out_4424158591711302447[34] = 0;
   out_4424158591711302447[35] = 0;
   out_4424158591711302447[36] = 0;
   out_4424158591711302447[37] = 0;
   out_4424158591711302447[38] = 0;
   out_4424158591711302447[39] = 0;
   out_4424158591711302447[40] = 0;
   out_4424158591711302447[41] = 0;
   out_4424158591711302447[42] = 0;
   out_4424158591711302447[43] = 0;
   out_4424158591711302447[44] = 1;
   out_4424158591711302447[45] = 0;
   out_4424158591711302447[46] = 0;
   out_4424158591711302447[47] = 0;
   out_4424158591711302447[48] = 0;
   out_4424158591711302447[49] = 0;
   out_4424158591711302447[50] = 0;
   out_4424158591711302447[51] = 0;
   out_4424158591711302447[52] = 0;
   out_4424158591711302447[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_344473380740746178) {
  err_fun(nom_x, delta_x, out_344473380740746178);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4108434708579598581) {
  inv_err_fun(nom_x, true_x, out_4108434708579598581);
}
void pose_H_mod_fun(double *state, double *out_4164102191359862340) {
  H_mod_fun(state, out_4164102191359862340);
}
void pose_f_fun(double *state, double dt, double *out_4564284934677531182) {
  f_fun(state,  dt, out_4564284934677531182);
}
void pose_F_fun(double *state, double dt, double *out_3815959544036495862) {
  F_fun(state,  dt, out_3815959544036495862);
}
void pose_h_4(double *state, double *unused, double *out_5176619770189279098) {
  h_4(state, unused, out_5176619770189279098);
}
void pose_H_4(double *state, double *unused, double *out_7506947024006674743) {
  H_4(state, unused, out_7506947024006674743);
}
void pose_h_10(double *state, double *unused, double *out_3938417234778753534) {
  h_10(state, unused, out_3938417234778753534);
}
void pose_H_10(double *state, double *unused, double *out_6648858649680822648) {
  H_10(state, unused, out_6648858649680822648);
}
void pose_h_13(double *state, double *unused, double *out_4815677438676061855) {
  h_13(state, unused, out_4815677438676061855);
}
void pose_H_13(double *state, double *unused, double *out_3673191560704150719) {
  H_13(state, unused, out_3673191560704150719);
}
void pose_h_14(double *state, double *unused, double *out_3587551776209664356) {
  h_14(state, unused, out_3587551776209664356);
}
void pose_H_14(double *state, double *unused, double *out_4424158591711302447) {
  H_14(state, unused, out_4424158591711302447);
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
