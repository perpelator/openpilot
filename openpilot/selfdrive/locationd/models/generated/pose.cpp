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
void err_fun(double *nom_x, double *delta_x, double *out_2190062198614897254) {
   out_2190062198614897254[0] = delta_x[0] + nom_x[0];
   out_2190062198614897254[1] = delta_x[1] + nom_x[1];
   out_2190062198614897254[2] = delta_x[2] + nom_x[2];
   out_2190062198614897254[3] = delta_x[3] + nom_x[3];
   out_2190062198614897254[4] = delta_x[4] + nom_x[4];
   out_2190062198614897254[5] = delta_x[5] + nom_x[5];
   out_2190062198614897254[6] = delta_x[6] + nom_x[6];
   out_2190062198614897254[7] = delta_x[7] + nom_x[7];
   out_2190062198614897254[8] = delta_x[8] + nom_x[8];
   out_2190062198614897254[9] = delta_x[9] + nom_x[9];
   out_2190062198614897254[10] = delta_x[10] + nom_x[10];
   out_2190062198614897254[11] = delta_x[11] + nom_x[11];
   out_2190062198614897254[12] = delta_x[12] + nom_x[12];
   out_2190062198614897254[13] = delta_x[13] + nom_x[13];
   out_2190062198614897254[14] = delta_x[14] + nom_x[14];
   out_2190062198614897254[15] = delta_x[15] + nom_x[15];
   out_2190062198614897254[16] = delta_x[16] + nom_x[16];
   out_2190062198614897254[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3666733708981547213) {
   out_3666733708981547213[0] = -nom_x[0] + true_x[0];
   out_3666733708981547213[1] = -nom_x[1] + true_x[1];
   out_3666733708981547213[2] = -nom_x[2] + true_x[2];
   out_3666733708981547213[3] = -nom_x[3] + true_x[3];
   out_3666733708981547213[4] = -nom_x[4] + true_x[4];
   out_3666733708981547213[5] = -nom_x[5] + true_x[5];
   out_3666733708981547213[6] = -nom_x[6] + true_x[6];
   out_3666733708981547213[7] = -nom_x[7] + true_x[7];
   out_3666733708981547213[8] = -nom_x[8] + true_x[8];
   out_3666733708981547213[9] = -nom_x[9] + true_x[9];
   out_3666733708981547213[10] = -nom_x[10] + true_x[10];
   out_3666733708981547213[11] = -nom_x[11] + true_x[11];
   out_3666733708981547213[12] = -nom_x[12] + true_x[12];
   out_3666733708981547213[13] = -nom_x[13] + true_x[13];
   out_3666733708981547213[14] = -nom_x[14] + true_x[14];
   out_3666733708981547213[15] = -nom_x[15] + true_x[15];
   out_3666733708981547213[16] = -nom_x[16] + true_x[16];
   out_3666733708981547213[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5588498242586901033) {
   out_5588498242586901033[0] = 1.0;
   out_5588498242586901033[1] = 0.0;
   out_5588498242586901033[2] = 0.0;
   out_5588498242586901033[3] = 0.0;
   out_5588498242586901033[4] = 0.0;
   out_5588498242586901033[5] = 0.0;
   out_5588498242586901033[6] = 0.0;
   out_5588498242586901033[7] = 0.0;
   out_5588498242586901033[8] = 0.0;
   out_5588498242586901033[9] = 0.0;
   out_5588498242586901033[10] = 0.0;
   out_5588498242586901033[11] = 0.0;
   out_5588498242586901033[12] = 0.0;
   out_5588498242586901033[13] = 0.0;
   out_5588498242586901033[14] = 0.0;
   out_5588498242586901033[15] = 0.0;
   out_5588498242586901033[16] = 0.0;
   out_5588498242586901033[17] = 0.0;
   out_5588498242586901033[18] = 0.0;
   out_5588498242586901033[19] = 1.0;
   out_5588498242586901033[20] = 0.0;
   out_5588498242586901033[21] = 0.0;
   out_5588498242586901033[22] = 0.0;
   out_5588498242586901033[23] = 0.0;
   out_5588498242586901033[24] = 0.0;
   out_5588498242586901033[25] = 0.0;
   out_5588498242586901033[26] = 0.0;
   out_5588498242586901033[27] = 0.0;
   out_5588498242586901033[28] = 0.0;
   out_5588498242586901033[29] = 0.0;
   out_5588498242586901033[30] = 0.0;
   out_5588498242586901033[31] = 0.0;
   out_5588498242586901033[32] = 0.0;
   out_5588498242586901033[33] = 0.0;
   out_5588498242586901033[34] = 0.0;
   out_5588498242586901033[35] = 0.0;
   out_5588498242586901033[36] = 0.0;
   out_5588498242586901033[37] = 0.0;
   out_5588498242586901033[38] = 1.0;
   out_5588498242586901033[39] = 0.0;
   out_5588498242586901033[40] = 0.0;
   out_5588498242586901033[41] = 0.0;
   out_5588498242586901033[42] = 0.0;
   out_5588498242586901033[43] = 0.0;
   out_5588498242586901033[44] = 0.0;
   out_5588498242586901033[45] = 0.0;
   out_5588498242586901033[46] = 0.0;
   out_5588498242586901033[47] = 0.0;
   out_5588498242586901033[48] = 0.0;
   out_5588498242586901033[49] = 0.0;
   out_5588498242586901033[50] = 0.0;
   out_5588498242586901033[51] = 0.0;
   out_5588498242586901033[52] = 0.0;
   out_5588498242586901033[53] = 0.0;
   out_5588498242586901033[54] = 0.0;
   out_5588498242586901033[55] = 0.0;
   out_5588498242586901033[56] = 0.0;
   out_5588498242586901033[57] = 1.0;
   out_5588498242586901033[58] = 0.0;
   out_5588498242586901033[59] = 0.0;
   out_5588498242586901033[60] = 0.0;
   out_5588498242586901033[61] = 0.0;
   out_5588498242586901033[62] = 0.0;
   out_5588498242586901033[63] = 0.0;
   out_5588498242586901033[64] = 0.0;
   out_5588498242586901033[65] = 0.0;
   out_5588498242586901033[66] = 0.0;
   out_5588498242586901033[67] = 0.0;
   out_5588498242586901033[68] = 0.0;
   out_5588498242586901033[69] = 0.0;
   out_5588498242586901033[70] = 0.0;
   out_5588498242586901033[71] = 0.0;
   out_5588498242586901033[72] = 0.0;
   out_5588498242586901033[73] = 0.0;
   out_5588498242586901033[74] = 0.0;
   out_5588498242586901033[75] = 0.0;
   out_5588498242586901033[76] = 1.0;
   out_5588498242586901033[77] = 0.0;
   out_5588498242586901033[78] = 0.0;
   out_5588498242586901033[79] = 0.0;
   out_5588498242586901033[80] = 0.0;
   out_5588498242586901033[81] = 0.0;
   out_5588498242586901033[82] = 0.0;
   out_5588498242586901033[83] = 0.0;
   out_5588498242586901033[84] = 0.0;
   out_5588498242586901033[85] = 0.0;
   out_5588498242586901033[86] = 0.0;
   out_5588498242586901033[87] = 0.0;
   out_5588498242586901033[88] = 0.0;
   out_5588498242586901033[89] = 0.0;
   out_5588498242586901033[90] = 0.0;
   out_5588498242586901033[91] = 0.0;
   out_5588498242586901033[92] = 0.0;
   out_5588498242586901033[93] = 0.0;
   out_5588498242586901033[94] = 0.0;
   out_5588498242586901033[95] = 1.0;
   out_5588498242586901033[96] = 0.0;
   out_5588498242586901033[97] = 0.0;
   out_5588498242586901033[98] = 0.0;
   out_5588498242586901033[99] = 0.0;
   out_5588498242586901033[100] = 0.0;
   out_5588498242586901033[101] = 0.0;
   out_5588498242586901033[102] = 0.0;
   out_5588498242586901033[103] = 0.0;
   out_5588498242586901033[104] = 0.0;
   out_5588498242586901033[105] = 0.0;
   out_5588498242586901033[106] = 0.0;
   out_5588498242586901033[107] = 0.0;
   out_5588498242586901033[108] = 0.0;
   out_5588498242586901033[109] = 0.0;
   out_5588498242586901033[110] = 0.0;
   out_5588498242586901033[111] = 0.0;
   out_5588498242586901033[112] = 0.0;
   out_5588498242586901033[113] = 0.0;
   out_5588498242586901033[114] = 1.0;
   out_5588498242586901033[115] = 0.0;
   out_5588498242586901033[116] = 0.0;
   out_5588498242586901033[117] = 0.0;
   out_5588498242586901033[118] = 0.0;
   out_5588498242586901033[119] = 0.0;
   out_5588498242586901033[120] = 0.0;
   out_5588498242586901033[121] = 0.0;
   out_5588498242586901033[122] = 0.0;
   out_5588498242586901033[123] = 0.0;
   out_5588498242586901033[124] = 0.0;
   out_5588498242586901033[125] = 0.0;
   out_5588498242586901033[126] = 0.0;
   out_5588498242586901033[127] = 0.0;
   out_5588498242586901033[128] = 0.0;
   out_5588498242586901033[129] = 0.0;
   out_5588498242586901033[130] = 0.0;
   out_5588498242586901033[131] = 0.0;
   out_5588498242586901033[132] = 0.0;
   out_5588498242586901033[133] = 1.0;
   out_5588498242586901033[134] = 0.0;
   out_5588498242586901033[135] = 0.0;
   out_5588498242586901033[136] = 0.0;
   out_5588498242586901033[137] = 0.0;
   out_5588498242586901033[138] = 0.0;
   out_5588498242586901033[139] = 0.0;
   out_5588498242586901033[140] = 0.0;
   out_5588498242586901033[141] = 0.0;
   out_5588498242586901033[142] = 0.0;
   out_5588498242586901033[143] = 0.0;
   out_5588498242586901033[144] = 0.0;
   out_5588498242586901033[145] = 0.0;
   out_5588498242586901033[146] = 0.0;
   out_5588498242586901033[147] = 0.0;
   out_5588498242586901033[148] = 0.0;
   out_5588498242586901033[149] = 0.0;
   out_5588498242586901033[150] = 0.0;
   out_5588498242586901033[151] = 0.0;
   out_5588498242586901033[152] = 1.0;
   out_5588498242586901033[153] = 0.0;
   out_5588498242586901033[154] = 0.0;
   out_5588498242586901033[155] = 0.0;
   out_5588498242586901033[156] = 0.0;
   out_5588498242586901033[157] = 0.0;
   out_5588498242586901033[158] = 0.0;
   out_5588498242586901033[159] = 0.0;
   out_5588498242586901033[160] = 0.0;
   out_5588498242586901033[161] = 0.0;
   out_5588498242586901033[162] = 0.0;
   out_5588498242586901033[163] = 0.0;
   out_5588498242586901033[164] = 0.0;
   out_5588498242586901033[165] = 0.0;
   out_5588498242586901033[166] = 0.0;
   out_5588498242586901033[167] = 0.0;
   out_5588498242586901033[168] = 0.0;
   out_5588498242586901033[169] = 0.0;
   out_5588498242586901033[170] = 0.0;
   out_5588498242586901033[171] = 1.0;
   out_5588498242586901033[172] = 0.0;
   out_5588498242586901033[173] = 0.0;
   out_5588498242586901033[174] = 0.0;
   out_5588498242586901033[175] = 0.0;
   out_5588498242586901033[176] = 0.0;
   out_5588498242586901033[177] = 0.0;
   out_5588498242586901033[178] = 0.0;
   out_5588498242586901033[179] = 0.0;
   out_5588498242586901033[180] = 0.0;
   out_5588498242586901033[181] = 0.0;
   out_5588498242586901033[182] = 0.0;
   out_5588498242586901033[183] = 0.0;
   out_5588498242586901033[184] = 0.0;
   out_5588498242586901033[185] = 0.0;
   out_5588498242586901033[186] = 0.0;
   out_5588498242586901033[187] = 0.0;
   out_5588498242586901033[188] = 0.0;
   out_5588498242586901033[189] = 0.0;
   out_5588498242586901033[190] = 1.0;
   out_5588498242586901033[191] = 0.0;
   out_5588498242586901033[192] = 0.0;
   out_5588498242586901033[193] = 0.0;
   out_5588498242586901033[194] = 0.0;
   out_5588498242586901033[195] = 0.0;
   out_5588498242586901033[196] = 0.0;
   out_5588498242586901033[197] = 0.0;
   out_5588498242586901033[198] = 0.0;
   out_5588498242586901033[199] = 0.0;
   out_5588498242586901033[200] = 0.0;
   out_5588498242586901033[201] = 0.0;
   out_5588498242586901033[202] = 0.0;
   out_5588498242586901033[203] = 0.0;
   out_5588498242586901033[204] = 0.0;
   out_5588498242586901033[205] = 0.0;
   out_5588498242586901033[206] = 0.0;
   out_5588498242586901033[207] = 0.0;
   out_5588498242586901033[208] = 0.0;
   out_5588498242586901033[209] = 1.0;
   out_5588498242586901033[210] = 0.0;
   out_5588498242586901033[211] = 0.0;
   out_5588498242586901033[212] = 0.0;
   out_5588498242586901033[213] = 0.0;
   out_5588498242586901033[214] = 0.0;
   out_5588498242586901033[215] = 0.0;
   out_5588498242586901033[216] = 0.0;
   out_5588498242586901033[217] = 0.0;
   out_5588498242586901033[218] = 0.0;
   out_5588498242586901033[219] = 0.0;
   out_5588498242586901033[220] = 0.0;
   out_5588498242586901033[221] = 0.0;
   out_5588498242586901033[222] = 0.0;
   out_5588498242586901033[223] = 0.0;
   out_5588498242586901033[224] = 0.0;
   out_5588498242586901033[225] = 0.0;
   out_5588498242586901033[226] = 0.0;
   out_5588498242586901033[227] = 0.0;
   out_5588498242586901033[228] = 1.0;
   out_5588498242586901033[229] = 0.0;
   out_5588498242586901033[230] = 0.0;
   out_5588498242586901033[231] = 0.0;
   out_5588498242586901033[232] = 0.0;
   out_5588498242586901033[233] = 0.0;
   out_5588498242586901033[234] = 0.0;
   out_5588498242586901033[235] = 0.0;
   out_5588498242586901033[236] = 0.0;
   out_5588498242586901033[237] = 0.0;
   out_5588498242586901033[238] = 0.0;
   out_5588498242586901033[239] = 0.0;
   out_5588498242586901033[240] = 0.0;
   out_5588498242586901033[241] = 0.0;
   out_5588498242586901033[242] = 0.0;
   out_5588498242586901033[243] = 0.0;
   out_5588498242586901033[244] = 0.0;
   out_5588498242586901033[245] = 0.0;
   out_5588498242586901033[246] = 0.0;
   out_5588498242586901033[247] = 1.0;
   out_5588498242586901033[248] = 0.0;
   out_5588498242586901033[249] = 0.0;
   out_5588498242586901033[250] = 0.0;
   out_5588498242586901033[251] = 0.0;
   out_5588498242586901033[252] = 0.0;
   out_5588498242586901033[253] = 0.0;
   out_5588498242586901033[254] = 0.0;
   out_5588498242586901033[255] = 0.0;
   out_5588498242586901033[256] = 0.0;
   out_5588498242586901033[257] = 0.0;
   out_5588498242586901033[258] = 0.0;
   out_5588498242586901033[259] = 0.0;
   out_5588498242586901033[260] = 0.0;
   out_5588498242586901033[261] = 0.0;
   out_5588498242586901033[262] = 0.0;
   out_5588498242586901033[263] = 0.0;
   out_5588498242586901033[264] = 0.0;
   out_5588498242586901033[265] = 0.0;
   out_5588498242586901033[266] = 1.0;
   out_5588498242586901033[267] = 0.0;
   out_5588498242586901033[268] = 0.0;
   out_5588498242586901033[269] = 0.0;
   out_5588498242586901033[270] = 0.0;
   out_5588498242586901033[271] = 0.0;
   out_5588498242586901033[272] = 0.0;
   out_5588498242586901033[273] = 0.0;
   out_5588498242586901033[274] = 0.0;
   out_5588498242586901033[275] = 0.0;
   out_5588498242586901033[276] = 0.0;
   out_5588498242586901033[277] = 0.0;
   out_5588498242586901033[278] = 0.0;
   out_5588498242586901033[279] = 0.0;
   out_5588498242586901033[280] = 0.0;
   out_5588498242586901033[281] = 0.0;
   out_5588498242586901033[282] = 0.0;
   out_5588498242586901033[283] = 0.0;
   out_5588498242586901033[284] = 0.0;
   out_5588498242586901033[285] = 1.0;
   out_5588498242586901033[286] = 0.0;
   out_5588498242586901033[287] = 0.0;
   out_5588498242586901033[288] = 0.0;
   out_5588498242586901033[289] = 0.0;
   out_5588498242586901033[290] = 0.0;
   out_5588498242586901033[291] = 0.0;
   out_5588498242586901033[292] = 0.0;
   out_5588498242586901033[293] = 0.0;
   out_5588498242586901033[294] = 0.0;
   out_5588498242586901033[295] = 0.0;
   out_5588498242586901033[296] = 0.0;
   out_5588498242586901033[297] = 0.0;
   out_5588498242586901033[298] = 0.0;
   out_5588498242586901033[299] = 0.0;
   out_5588498242586901033[300] = 0.0;
   out_5588498242586901033[301] = 0.0;
   out_5588498242586901033[302] = 0.0;
   out_5588498242586901033[303] = 0.0;
   out_5588498242586901033[304] = 1.0;
   out_5588498242586901033[305] = 0.0;
   out_5588498242586901033[306] = 0.0;
   out_5588498242586901033[307] = 0.0;
   out_5588498242586901033[308] = 0.0;
   out_5588498242586901033[309] = 0.0;
   out_5588498242586901033[310] = 0.0;
   out_5588498242586901033[311] = 0.0;
   out_5588498242586901033[312] = 0.0;
   out_5588498242586901033[313] = 0.0;
   out_5588498242586901033[314] = 0.0;
   out_5588498242586901033[315] = 0.0;
   out_5588498242586901033[316] = 0.0;
   out_5588498242586901033[317] = 0.0;
   out_5588498242586901033[318] = 0.0;
   out_5588498242586901033[319] = 0.0;
   out_5588498242586901033[320] = 0.0;
   out_5588498242586901033[321] = 0.0;
   out_5588498242586901033[322] = 0.0;
   out_5588498242586901033[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5963591322544439836) {
   out_5963591322544439836[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5963591322544439836[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5963591322544439836[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5963591322544439836[3] = dt*state[12] + state[3];
   out_5963591322544439836[4] = dt*state[13] + state[4];
   out_5963591322544439836[5] = dt*state[14] + state[5];
   out_5963591322544439836[6] = state[6];
   out_5963591322544439836[7] = state[7];
   out_5963591322544439836[8] = state[8];
   out_5963591322544439836[9] = state[9];
   out_5963591322544439836[10] = state[10];
   out_5963591322544439836[11] = state[11];
   out_5963591322544439836[12] = state[12];
   out_5963591322544439836[13] = state[13];
   out_5963591322544439836[14] = state[14];
   out_5963591322544439836[15] = state[15];
   out_5963591322544439836[16] = state[16];
   out_5963591322544439836[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4216445941326980181) {
   out_4216445941326980181[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4216445941326980181[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4216445941326980181[2] = 0;
   out_4216445941326980181[3] = 0;
   out_4216445941326980181[4] = 0;
   out_4216445941326980181[5] = 0;
   out_4216445941326980181[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4216445941326980181[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4216445941326980181[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4216445941326980181[9] = 0;
   out_4216445941326980181[10] = 0;
   out_4216445941326980181[11] = 0;
   out_4216445941326980181[12] = 0;
   out_4216445941326980181[13] = 0;
   out_4216445941326980181[14] = 0;
   out_4216445941326980181[15] = 0;
   out_4216445941326980181[16] = 0;
   out_4216445941326980181[17] = 0;
   out_4216445941326980181[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4216445941326980181[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4216445941326980181[20] = 0;
   out_4216445941326980181[21] = 0;
   out_4216445941326980181[22] = 0;
   out_4216445941326980181[23] = 0;
   out_4216445941326980181[24] = 0;
   out_4216445941326980181[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4216445941326980181[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4216445941326980181[27] = 0;
   out_4216445941326980181[28] = 0;
   out_4216445941326980181[29] = 0;
   out_4216445941326980181[30] = 0;
   out_4216445941326980181[31] = 0;
   out_4216445941326980181[32] = 0;
   out_4216445941326980181[33] = 0;
   out_4216445941326980181[34] = 0;
   out_4216445941326980181[35] = 0;
   out_4216445941326980181[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4216445941326980181[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4216445941326980181[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4216445941326980181[39] = 0;
   out_4216445941326980181[40] = 0;
   out_4216445941326980181[41] = 0;
   out_4216445941326980181[42] = 0;
   out_4216445941326980181[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4216445941326980181[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4216445941326980181[45] = 0;
   out_4216445941326980181[46] = 0;
   out_4216445941326980181[47] = 0;
   out_4216445941326980181[48] = 0;
   out_4216445941326980181[49] = 0;
   out_4216445941326980181[50] = 0;
   out_4216445941326980181[51] = 0;
   out_4216445941326980181[52] = 0;
   out_4216445941326980181[53] = 0;
   out_4216445941326980181[54] = 0;
   out_4216445941326980181[55] = 0;
   out_4216445941326980181[56] = 0;
   out_4216445941326980181[57] = 1;
   out_4216445941326980181[58] = 0;
   out_4216445941326980181[59] = 0;
   out_4216445941326980181[60] = 0;
   out_4216445941326980181[61] = 0;
   out_4216445941326980181[62] = 0;
   out_4216445941326980181[63] = 0;
   out_4216445941326980181[64] = 0;
   out_4216445941326980181[65] = 0;
   out_4216445941326980181[66] = dt;
   out_4216445941326980181[67] = 0;
   out_4216445941326980181[68] = 0;
   out_4216445941326980181[69] = 0;
   out_4216445941326980181[70] = 0;
   out_4216445941326980181[71] = 0;
   out_4216445941326980181[72] = 0;
   out_4216445941326980181[73] = 0;
   out_4216445941326980181[74] = 0;
   out_4216445941326980181[75] = 0;
   out_4216445941326980181[76] = 1;
   out_4216445941326980181[77] = 0;
   out_4216445941326980181[78] = 0;
   out_4216445941326980181[79] = 0;
   out_4216445941326980181[80] = 0;
   out_4216445941326980181[81] = 0;
   out_4216445941326980181[82] = 0;
   out_4216445941326980181[83] = 0;
   out_4216445941326980181[84] = 0;
   out_4216445941326980181[85] = dt;
   out_4216445941326980181[86] = 0;
   out_4216445941326980181[87] = 0;
   out_4216445941326980181[88] = 0;
   out_4216445941326980181[89] = 0;
   out_4216445941326980181[90] = 0;
   out_4216445941326980181[91] = 0;
   out_4216445941326980181[92] = 0;
   out_4216445941326980181[93] = 0;
   out_4216445941326980181[94] = 0;
   out_4216445941326980181[95] = 1;
   out_4216445941326980181[96] = 0;
   out_4216445941326980181[97] = 0;
   out_4216445941326980181[98] = 0;
   out_4216445941326980181[99] = 0;
   out_4216445941326980181[100] = 0;
   out_4216445941326980181[101] = 0;
   out_4216445941326980181[102] = 0;
   out_4216445941326980181[103] = 0;
   out_4216445941326980181[104] = dt;
   out_4216445941326980181[105] = 0;
   out_4216445941326980181[106] = 0;
   out_4216445941326980181[107] = 0;
   out_4216445941326980181[108] = 0;
   out_4216445941326980181[109] = 0;
   out_4216445941326980181[110] = 0;
   out_4216445941326980181[111] = 0;
   out_4216445941326980181[112] = 0;
   out_4216445941326980181[113] = 0;
   out_4216445941326980181[114] = 1;
   out_4216445941326980181[115] = 0;
   out_4216445941326980181[116] = 0;
   out_4216445941326980181[117] = 0;
   out_4216445941326980181[118] = 0;
   out_4216445941326980181[119] = 0;
   out_4216445941326980181[120] = 0;
   out_4216445941326980181[121] = 0;
   out_4216445941326980181[122] = 0;
   out_4216445941326980181[123] = 0;
   out_4216445941326980181[124] = 0;
   out_4216445941326980181[125] = 0;
   out_4216445941326980181[126] = 0;
   out_4216445941326980181[127] = 0;
   out_4216445941326980181[128] = 0;
   out_4216445941326980181[129] = 0;
   out_4216445941326980181[130] = 0;
   out_4216445941326980181[131] = 0;
   out_4216445941326980181[132] = 0;
   out_4216445941326980181[133] = 1;
   out_4216445941326980181[134] = 0;
   out_4216445941326980181[135] = 0;
   out_4216445941326980181[136] = 0;
   out_4216445941326980181[137] = 0;
   out_4216445941326980181[138] = 0;
   out_4216445941326980181[139] = 0;
   out_4216445941326980181[140] = 0;
   out_4216445941326980181[141] = 0;
   out_4216445941326980181[142] = 0;
   out_4216445941326980181[143] = 0;
   out_4216445941326980181[144] = 0;
   out_4216445941326980181[145] = 0;
   out_4216445941326980181[146] = 0;
   out_4216445941326980181[147] = 0;
   out_4216445941326980181[148] = 0;
   out_4216445941326980181[149] = 0;
   out_4216445941326980181[150] = 0;
   out_4216445941326980181[151] = 0;
   out_4216445941326980181[152] = 1;
   out_4216445941326980181[153] = 0;
   out_4216445941326980181[154] = 0;
   out_4216445941326980181[155] = 0;
   out_4216445941326980181[156] = 0;
   out_4216445941326980181[157] = 0;
   out_4216445941326980181[158] = 0;
   out_4216445941326980181[159] = 0;
   out_4216445941326980181[160] = 0;
   out_4216445941326980181[161] = 0;
   out_4216445941326980181[162] = 0;
   out_4216445941326980181[163] = 0;
   out_4216445941326980181[164] = 0;
   out_4216445941326980181[165] = 0;
   out_4216445941326980181[166] = 0;
   out_4216445941326980181[167] = 0;
   out_4216445941326980181[168] = 0;
   out_4216445941326980181[169] = 0;
   out_4216445941326980181[170] = 0;
   out_4216445941326980181[171] = 1;
   out_4216445941326980181[172] = 0;
   out_4216445941326980181[173] = 0;
   out_4216445941326980181[174] = 0;
   out_4216445941326980181[175] = 0;
   out_4216445941326980181[176] = 0;
   out_4216445941326980181[177] = 0;
   out_4216445941326980181[178] = 0;
   out_4216445941326980181[179] = 0;
   out_4216445941326980181[180] = 0;
   out_4216445941326980181[181] = 0;
   out_4216445941326980181[182] = 0;
   out_4216445941326980181[183] = 0;
   out_4216445941326980181[184] = 0;
   out_4216445941326980181[185] = 0;
   out_4216445941326980181[186] = 0;
   out_4216445941326980181[187] = 0;
   out_4216445941326980181[188] = 0;
   out_4216445941326980181[189] = 0;
   out_4216445941326980181[190] = 1;
   out_4216445941326980181[191] = 0;
   out_4216445941326980181[192] = 0;
   out_4216445941326980181[193] = 0;
   out_4216445941326980181[194] = 0;
   out_4216445941326980181[195] = 0;
   out_4216445941326980181[196] = 0;
   out_4216445941326980181[197] = 0;
   out_4216445941326980181[198] = 0;
   out_4216445941326980181[199] = 0;
   out_4216445941326980181[200] = 0;
   out_4216445941326980181[201] = 0;
   out_4216445941326980181[202] = 0;
   out_4216445941326980181[203] = 0;
   out_4216445941326980181[204] = 0;
   out_4216445941326980181[205] = 0;
   out_4216445941326980181[206] = 0;
   out_4216445941326980181[207] = 0;
   out_4216445941326980181[208] = 0;
   out_4216445941326980181[209] = 1;
   out_4216445941326980181[210] = 0;
   out_4216445941326980181[211] = 0;
   out_4216445941326980181[212] = 0;
   out_4216445941326980181[213] = 0;
   out_4216445941326980181[214] = 0;
   out_4216445941326980181[215] = 0;
   out_4216445941326980181[216] = 0;
   out_4216445941326980181[217] = 0;
   out_4216445941326980181[218] = 0;
   out_4216445941326980181[219] = 0;
   out_4216445941326980181[220] = 0;
   out_4216445941326980181[221] = 0;
   out_4216445941326980181[222] = 0;
   out_4216445941326980181[223] = 0;
   out_4216445941326980181[224] = 0;
   out_4216445941326980181[225] = 0;
   out_4216445941326980181[226] = 0;
   out_4216445941326980181[227] = 0;
   out_4216445941326980181[228] = 1;
   out_4216445941326980181[229] = 0;
   out_4216445941326980181[230] = 0;
   out_4216445941326980181[231] = 0;
   out_4216445941326980181[232] = 0;
   out_4216445941326980181[233] = 0;
   out_4216445941326980181[234] = 0;
   out_4216445941326980181[235] = 0;
   out_4216445941326980181[236] = 0;
   out_4216445941326980181[237] = 0;
   out_4216445941326980181[238] = 0;
   out_4216445941326980181[239] = 0;
   out_4216445941326980181[240] = 0;
   out_4216445941326980181[241] = 0;
   out_4216445941326980181[242] = 0;
   out_4216445941326980181[243] = 0;
   out_4216445941326980181[244] = 0;
   out_4216445941326980181[245] = 0;
   out_4216445941326980181[246] = 0;
   out_4216445941326980181[247] = 1;
   out_4216445941326980181[248] = 0;
   out_4216445941326980181[249] = 0;
   out_4216445941326980181[250] = 0;
   out_4216445941326980181[251] = 0;
   out_4216445941326980181[252] = 0;
   out_4216445941326980181[253] = 0;
   out_4216445941326980181[254] = 0;
   out_4216445941326980181[255] = 0;
   out_4216445941326980181[256] = 0;
   out_4216445941326980181[257] = 0;
   out_4216445941326980181[258] = 0;
   out_4216445941326980181[259] = 0;
   out_4216445941326980181[260] = 0;
   out_4216445941326980181[261] = 0;
   out_4216445941326980181[262] = 0;
   out_4216445941326980181[263] = 0;
   out_4216445941326980181[264] = 0;
   out_4216445941326980181[265] = 0;
   out_4216445941326980181[266] = 1;
   out_4216445941326980181[267] = 0;
   out_4216445941326980181[268] = 0;
   out_4216445941326980181[269] = 0;
   out_4216445941326980181[270] = 0;
   out_4216445941326980181[271] = 0;
   out_4216445941326980181[272] = 0;
   out_4216445941326980181[273] = 0;
   out_4216445941326980181[274] = 0;
   out_4216445941326980181[275] = 0;
   out_4216445941326980181[276] = 0;
   out_4216445941326980181[277] = 0;
   out_4216445941326980181[278] = 0;
   out_4216445941326980181[279] = 0;
   out_4216445941326980181[280] = 0;
   out_4216445941326980181[281] = 0;
   out_4216445941326980181[282] = 0;
   out_4216445941326980181[283] = 0;
   out_4216445941326980181[284] = 0;
   out_4216445941326980181[285] = 1;
   out_4216445941326980181[286] = 0;
   out_4216445941326980181[287] = 0;
   out_4216445941326980181[288] = 0;
   out_4216445941326980181[289] = 0;
   out_4216445941326980181[290] = 0;
   out_4216445941326980181[291] = 0;
   out_4216445941326980181[292] = 0;
   out_4216445941326980181[293] = 0;
   out_4216445941326980181[294] = 0;
   out_4216445941326980181[295] = 0;
   out_4216445941326980181[296] = 0;
   out_4216445941326980181[297] = 0;
   out_4216445941326980181[298] = 0;
   out_4216445941326980181[299] = 0;
   out_4216445941326980181[300] = 0;
   out_4216445941326980181[301] = 0;
   out_4216445941326980181[302] = 0;
   out_4216445941326980181[303] = 0;
   out_4216445941326980181[304] = 1;
   out_4216445941326980181[305] = 0;
   out_4216445941326980181[306] = 0;
   out_4216445941326980181[307] = 0;
   out_4216445941326980181[308] = 0;
   out_4216445941326980181[309] = 0;
   out_4216445941326980181[310] = 0;
   out_4216445941326980181[311] = 0;
   out_4216445941326980181[312] = 0;
   out_4216445941326980181[313] = 0;
   out_4216445941326980181[314] = 0;
   out_4216445941326980181[315] = 0;
   out_4216445941326980181[316] = 0;
   out_4216445941326980181[317] = 0;
   out_4216445941326980181[318] = 0;
   out_4216445941326980181[319] = 0;
   out_4216445941326980181[320] = 0;
   out_4216445941326980181[321] = 0;
   out_4216445941326980181[322] = 0;
   out_4216445941326980181[323] = 1;
}
void h_4(double *state, double *unused, double *out_3737251711666685743) {
   out_3737251711666685743[0] = state[6] + state[9];
   out_3737251711666685743[1] = state[7] + state[10];
   out_3737251711666685743[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2513043596385511517) {
   out_2513043596385511517[0] = 0;
   out_2513043596385511517[1] = 0;
   out_2513043596385511517[2] = 0;
   out_2513043596385511517[3] = 0;
   out_2513043596385511517[4] = 0;
   out_2513043596385511517[5] = 0;
   out_2513043596385511517[6] = 1;
   out_2513043596385511517[7] = 0;
   out_2513043596385511517[8] = 0;
   out_2513043596385511517[9] = 1;
   out_2513043596385511517[10] = 0;
   out_2513043596385511517[11] = 0;
   out_2513043596385511517[12] = 0;
   out_2513043596385511517[13] = 0;
   out_2513043596385511517[14] = 0;
   out_2513043596385511517[15] = 0;
   out_2513043596385511517[16] = 0;
   out_2513043596385511517[17] = 0;
   out_2513043596385511517[18] = 0;
   out_2513043596385511517[19] = 0;
   out_2513043596385511517[20] = 0;
   out_2513043596385511517[21] = 0;
   out_2513043596385511517[22] = 0;
   out_2513043596385511517[23] = 0;
   out_2513043596385511517[24] = 0;
   out_2513043596385511517[25] = 1;
   out_2513043596385511517[26] = 0;
   out_2513043596385511517[27] = 0;
   out_2513043596385511517[28] = 1;
   out_2513043596385511517[29] = 0;
   out_2513043596385511517[30] = 0;
   out_2513043596385511517[31] = 0;
   out_2513043596385511517[32] = 0;
   out_2513043596385511517[33] = 0;
   out_2513043596385511517[34] = 0;
   out_2513043596385511517[35] = 0;
   out_2513043596385511517[36] = 0;
   out_2513043596385511517[37] = 0;
   out_2513043596385511517[38] = 0;
   out_2513043596385511517[39] = 0;
   out_2513043596385511517[40] = 0;
   out_2513043596385511517[41] = 0;
   out_2513043596385511517[42] = 0;
   out_2513043596385511517[43] = 0;
   out_2513043596385511517[44] = 1;
   out_2513043596385511517[45] = 0;
   out_2513043596385511517[46] = 0;
   out_2513043596385511517[47] = 1;
   out_2513043596385511517[48] = 0;
   out_2513043596385511517[49] = 0;
   out_2513043596385511517[50] = 0;
   out_2513043596385511517[51] = 0;
   out_2513043596385511517[52] = 0;
   out_2513043596385511517[53] = 0;
}
void h_10(double *state, double *unused, double *out_4235298866383641229) {
   out_4235298866383641229[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4235298866383641229[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4235298866383641229[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1231916949832137249) {
   out_1231916949832137249[0] = 0;
   out_1231916949832137249[1] = 9.8100000000000005*cos(state[1]);
   out_1231916949832137249[2] = 0;
   out_1231916949832137249[3] = 0;
   out_1231916949832137249[4] = -state[8];
   out_1231916949832137249[5] = state[7];
   out_1231916949832137249[6] = 0;
   out_1231916949832137249[7] = state[5];
   out_1231916949832137249[8] = -state[4];
   out_1231916949832137249[9] = 0;
   out_1231916949832137249[10] = 0;
   out_1231916949832137249[11] = 0;
   out_1231916949832137249[12] = 1;
   out_1231916949832137249[13] = 0;
   out_1231916949832137249[14] = 0;
   out_1231916949832137249[15] = 1;
   out_1231916949832137249[16] = 0;
   out_1231916949832137249[17] = 0;
   out_1231916949832137249[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1231916949832137249[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1231916949832137249[20] = 0;
   out_1231916949832137249[21] = state[8];
   out_1231916949832137249[22] = 0;
   out_1231916949832137249[23] = -state[6];
   out_1231916949832137249[24] = -state[5];
   out_1231916949832137249[25] = 0;
   out_1231916949832137249[26] = state[3];
   out_1231916949832137249[27] = 0;
   out_1231916949832137249[28] = 0;
   out_1231916949832137249[29] = 0;
   out_1231916949832137249[30] = 0;
   out_1231916949832137249[31] = 1;
   out_1231916949832137249[32] = 0;
   out_1231916949832137249[33] = 0;
   out_1231916949832137249[34] = 1;
   out_1231916949832137249[35] = 0;
   out_1231916949832137249[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1231916949832137249[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1231916949832137249[38] = 0;
   out_1231916949832137249[39] = -state[7];
   out_1231916949832137249[40] = state[6];
   out_1231916949832137249[41] = 0;
   out_1231916949832137249[42] = state[4];
   out_1231916949832137249[43] = -state[3];
   out_1231916949832137249[44] = 0;
   out_1231916949832137249[45] = 0;
   out_1231916949832137249[46] = 0;
   out_1231916949832137249[47] = 0;
   out_1231916949832137249[48] = 0;
   out_1231916949832137249[49] = 0;
   out_1231916949832137249[50] = 1;
   out_1231916949832137249[51] = 0;
   out_1231916949832137249[52] = 0;
   out_1231916949832137249[53] = 1;
}
void h_13(double *state, double *unused, double *out_1352268286567099876) {
   out_1352268286567099876[0] = state[3];
   out_1352268286567099876[1] = state[4];
   out_1352268286567099876[2] = state[5];
}
void H_13(double *state, double *unused, double *out_699230228946821284) {
   out_699230228946821284[0] = 0;
   out_699230228946821284[1] = 0;
   out_699230228946821284[2] = 0;
   out_699230228946821284[3] = 1;
   out_699230228946821284[4] = 0;
   out_699230228946821284[5] = 0;
   out_699230228946821284[6] = 0;
   out_699230228946821284[7] = 0;
   out_699230228946821284[8] = 0;
   out_699230228946821284[9] = 0;
   out_699230228946821284[10] = 0;
   out_699230228946821284[11] = 0;
   out_699230228946821284[12] = 0;
   out_699230228946821284[13] = 0;
   out_699230228946821284[14] = 0;
   out_699230228946821284[15] = 0;
   out_699230228946821284[16] = 0;
   out_699230228946821284[17] = 0;
   out_699230228946821284[18] = 0;
   out_699230228946821284[19] = 0;
   out_699230228946821284[20] = 0;
   out_699230228946821284[21] = 0;
   out_699230228946821284[22] = 1;
   out_699230228946821284[23] = 0;
   out_699230228946821284[24] = 0;
   out_699230228946821284[25] = 0;
   out_699230228946821284[26] = 0;
   out_699230228946821284[27] = 0;
   out_699230228946821284[28] = 0;
   out_699230228946821284[29] = 0;
   out_699230228946821284[30] = 0;
   out_699230228946821284[31] = 0;
   out_699230228946821284[32] = 0;
   out_699230228946821284[33] = 0;
   out_699230228946821284[34] = 0;
   out_699230228946821284[35] = 0;
   out_699230228946821284[36] = 0;
   out_699230228946821284[37] = 0;
   out_699230228946821284[38] = 0;
   out_699230228946821284[39] = 0;
   out_699230228946821284[40] = 0;
   out_699230228946821284[41] = 1;
   out_699230228946821284[42] = 0;
   out_699230228946821284[43] = 0;
   out_699230228946821284[44] = 0;
   out_699230228946821284[45] = 0;
   out_699230228946821284[46] = 0;
   out_699230228946821284[47] = 0;
   out_699230228946821284[48] = 0;
   out_699230228946821284[49] = 0;
   out_699230228946821284[50] = 0;
   out_699230228946821284[51] = 0;
   out_699230228946821284[52] = 0;
   out_699230228946821284[53] = 0;
}
void h_14(double *state, double *unused, double *out_425266302924166352) {
   out_425266302924166352[0] = state[6];
   out_425266302924166352[1] = state[7];
   out_425266302924166352[2] = state[8];
}
void H_14(double *state, double *unused, double *out_1450197259953973012) {
   out_1450197259953973012[0] = 0;
   out_1450197259953973012[1] = 0;
   out_1450197259953973012[2] = 0;
   out_1450197259953973012[3] = 0;
   out_1450197259953973012[4] = 0;
   out_1450197259953973012[5] = 0;
   out_1450197259953973012[6] = 1;
   out_1450197259953973012[7] = 0;
   out_1450197259953973012[8] = 0;
   out_1450197259953973012[9] = 0;
   out_1450197259953973012[10] = 0;
   out_1450197259953973012[11] = 0;
   out_1450197259953973012[12] = 0;
   out_1450197259953973012[13] = 0;
   out_1450197259953973012[14] = 0;
   out_1450197259953973012[15] = 0;
   out_1450197259953973012[16] = 0;
   out_1450197259953973012[17] = 0;
   out_1450197259953973012[18] = 0;
   out_1450197259953973012[19] = 0;
   out_1450197259953973012[20] = 0;
   out_1450197259953973012[21] = 0;
   out_1450197259953973012[22] = 0;
   out_1450197259953973012[23] = 0;
   out_1450197259953973012[24] = 0;
   out_1450197259953973012[25] = 1;
   out_1450197259953973012[26] = 0;
   out_1450197259953973012[27] = 0;
   out_1450197259953973012[28] = 0;
   out_1450197259953973012[29] = 0;
   out_1450197259953973012[30] = 0;
   out_1450197259953973012[31] = 0;
   out_1450197259953973012[32] = 0;
   out_1450197259953973012[33] = 0;
   out_1450197259953973012[34] = 0;
   out_1450197259953973012[35] = 0;
   out_1450197259953973012[36] = 0;
   out_1450197259953973012[37] = 0;
   out_1450197259953973012[38] = 0;
   out_1450197259953973012[39] = 0;
   out_1450197259953973012[40] = 0;
   out_1450197259953973012[41] = 0;
   out_1450197259953973012[42] = 0;
   out_1450197259953973012[43] = 0;
   out_1450197259953973012[44] = 1;
   out_1450197259953973012[45] = 0;
   out_1450197259953973012[46] = 0;
   out_1450197259953973012[47] = 0;
   out_1450197259953973012[48] = 0;
   out_1450197259953973012[49] = 0;
   out_1450197259953973012[50] = 0;
   out_1450197259953973012[51] = 0;
   out_1450197259953973012[52] = 0;
   out_1450197259953973012[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2190062198614897254) {
  err_fun(nom_x, delta_x, out_2190062198614897254);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3666733708981547213) {
  inv_err_fun(nom_x, true_x, out_3666733708981547213);
}
void pose_H_mod_fun(double *state, double *out_5588498242586901033) {
  H_mod_fun(state, out_5588498242586901033);
}
void pose_f_fun(double *state, double dt, double *out_5963591322544439836) {
  f_fun(state,  dt, out_5963591322544439836);
}
void pose_F_fun(double *state, double dt, double *out_4216445941326980181) {
  F_fun(state,  dt, out_4216445941326980181);
}
void pose_h_4(double *state, double *unused, double *out_3737251711666685743) {
  h_4(state, unused, out_3737251711666685743);
}
void pose_H_4(double *state, double *unused, double *out_2513043596385511517) {
  H_4(state, unused, out_2513043596385511517);
}
void pose_h_10(double *state, double *unused, double *out_4235298866383641229) {
  h_10(state, unused, out_4235298866383641229);
}
void pose_H_10(double *state, double *unused, double *out_1231916949832137249) {
  H_10(state, unused, out_1231916949832137249);
}
void pose_h_13(double *state, double *unused, double *out_1352268286567099876) {
  h_13(state, unused, out_1352268286567099876);
}
void pose_H_13(double *state, double *unused, double *out_699230228946821284) {
  H_13(state, unused, out_699230228946821284);
}
void pose_h_14(double *state, double *unused, double *out_425266302924166352) {
  h_14(state, unused, out_425266302924166352);
}
void pose_H_14(double *state, double *unused, double *out_1450197259953973012) {
  H_14(state, unused, out_1450197259953973012);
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
