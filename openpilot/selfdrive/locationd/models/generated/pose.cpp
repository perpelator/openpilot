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
void err_fun(double *nom_x, double *delta_x, double *out_3110110397444316056) {
   out_3110110397444316056[0] = delta_x[0] + nom_x[0];
   out_3110110397444316056[1] = delta_x[1] + nom_x[1];
   out_3110110397444316056[2] = delta_x[2] + nom_x[2];
   out_3110110397444316056[3] = delta_x[3] + nom_x[3];
   out_3110110397444316056[4] = delta_x[4] + nom_x[4];
   out_3110110397444316056[5] = delta_x[5] + nom_x[5];
   out_3110110397444316056[6] = delta_x[6] + nom_x[6];
   out_3110110397444316056[7] = delta_x[7] + nom_x[7];
   out_3110110397444316056[8] = delta_x[8] + nom_x[8];
   out_3110110397444316056[9] = delta_x[9] + nom_x[9];
   out_3110110397444316056[10] = delta_x[10] + nom_x[10];
   out_3110110397444316056[11] = delta_x[11] + nom_x[11];
   out_3110110397444316056[12] = delta_x[12] + nom_x[12];
   out_3110110397444316056[13] = delta_x[13] + nom_x[13];
   out_3110110397444316056[14] = delta_x[14] + nom_x[14];
   out_3110110397444316056[15] = delta_x[15] + nom_x[15];
   out_3110110397444316056[16] = delta_x[16] + nom_x[16];
   out_3110110397444316056[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7562200131514181649) {
   out_7562200131514181649[0] = -nom_x[0] + true_x[0];
   out_7562200131514181649[1] = -nom_x[1] + true_x[1];
   out_7562200131514181649[2] = -nom_x[2] + true_x[2];
   out_7562200131514181649[3] = -nom_x[3] + true_x[3];
   out_7562200131514181649[4] = -nom_x[4] + true_x[4];
   out_7562200131514181649[5] = -nom_x[5] + true_x[5];
   out_7562200131514181649[6] = -nom_x[6] + true_x[6];
   out_7562200131514181649[7] = -nom_x[7] + true_x[7];
   out_7562200131514181649[8] = -nom_x[8] + true_x[8];
   out_7562200131514181649[9] = -nom_x[9] + true_x[9];
   out_7562200131514181649[10] = -nom_x[10] + true_x[10];
   out_7562200131514181649[11] = -nom_x[11] + true_x[11];
   out_7562200131514181649[12] = -nom_x[12] + true_x[12];
   out_7562200131514181649[13] = -nom_x[13] + true_x[13];
   out_7562200131514181649[14] = -nom_x[14] + true_x[14];
   out_7562200131514181649[15] = -nom_x[15] + true_x[15];
   out_7562200131514181649[16] = -nom_x[16] + true_x[16];
   out_7562200131514181649[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1769822006271652963) {
   out_1769822006271652963[0] = 1.0;
   out_1769822006271652963[1] = 0.0;
   out_1769822006271652963[2] = 0.0;
   out_1769822006271652963[3] = 0.0;
   out_1769822006271652963[4] = 0.0;
   out_1769822006271652963[5] = 0.0;
   out_1769822006271652963[6] = 0.0;
   out_1769822006271652963[7] = 0.0;
   out_1769822006271652963[8] = 0.0;
   out_1769822006271652963[9] = 0.0;
   out_1769822006271652963[10] = 0.0;
   out_1769822006271652963[11] = 0.0;
   out_1769822006271652963[12] = 0.0;
   out_1769822006271652963[13] = 0.0;
   out_1769822006271652963[14] = 0.0;
   out_1769822006271652963[15] = 0.0;
   out_1769822006271652963[16] = 0.0;
   out_1769822006271652963[17] = 0.0;
   out_1769822006271652963[18] = 0.0;
   out_1769822006271652963[19] = 1.0;
   out_1769822006271652963[20] = 0.0;
   out_1769822006271652963[21] = 0.0;
   out_1769822006271652963[22] = 0.0;
   out_1769822006271652963[23] = 0.0;
   out_1769822006271652963[24] = 0.0;
   out_1769822006271652963[25] = 0.0;
   out_1769822006271652963[26] = 0.0;
   out_1769822006271652963[27] = 0.0;
   out_1769822006271652963[28] = 0.0;
   out_1769822006271652963[29] = 0.0;
   out_1769822006271652963[30] = 0.0;
   out_1769822006271652963[31] = 0.0;
   out_1769822006271652963[32] = 0.0;
   out_1769822006271652963[33] = 0.0;
   out_1769822006271652963[34] = 0.0;
   out_1769822006271652963[35] = 0.0;
   out_1769822006271652963[36] = 0.0;
   out_1769822006271652963[37] = 0.0;
   out_1769822006271652963[38] = 1.0;
   out_1769822006271652963[39] = 0.0;
   out_1769822006271652963[40] = 0.0;
   out_1769822006271652963[41] = 0.0;
   out_1769822006271652963[42] = 0.0;
   out_1769822006271652963[43] = 0.0;
   out_1769822006271652963[44] = 0.0;
   out_1769822006271652963[45] = 0.0;
   out_1769822006271652963[46] = 0.0;
   out_1769822006271652963[47] = 0.0;
   out_1769822006271652963[48] = 0.0;
   out_1769822006271652963[49] = 0.0;
   out_1769822006271652963[50] = 0.0;
   out_1769822006271652963[51] = 0.0;
   out_1769822006271652963[52] = 0.0;
   out_1769822006271652963[53] = 0.0;
   out_1769822006271652963[54] = 0.0;
   out_1769822006271652963[55] = 0.0;
   out_1769822006271652963[56] = 0.0;
   out_1769822006271652963[57] = 1.0;
   out_1769822006271652963[58] = 0.0;
   out_1769822006271652963[59] = 0.0;
   out_1769822006271652963[60] = 0.0;
   out_1769822006271652963[61] = 0.0;
   out_1769822006271652963[62] = 0.0;
   out_1769822006271652963[63] = 0.0;
   out_1769822006271652963[64] = 0.0;
   out_1769822006271652963[65] = 0.0;
   out_1769822006271652963[66] = 0.0;
   out_1769822006271652963[67] = 0.0;
   out_1769822006271652963[68] = 0.0;
   out_1769822006271652963[69] = 0.0;
   out_1769822006271652963[70] = 0.0;
   out_1769822006271652963[71] = 0.0;
   out_1769822006271652963[72] = 0.0;
   out_1769822006271652963[73] = 0.0;
   out_1769822006271652963[74] = 0.0;
   out_1769822006271652963[75] = 0.0;
   out_1769822006271652963[76] = 1.0;
   out_1769822006271652963[77] = 0.0;
   out_1769822006271652963[78] = 0.0;
   out_1769822006271652963[79] = 0.0;
   out_1769822006271652963[80] = 0.0;
   out_1769822006271652963[81] = 0.0;
   out_1769822006271652963[82] = 0.0;
   out_1769822006271652963[83] = 0.0;
   out_1769822006271652963[84] = 0.0;
   out_1769822006271652963[85] = 0.0;
   out_1769822006271652963[86] = 0.0;
   out_1769822006271652963[87] = 0.0;
   out_1769822006271652963[88] = 0.0;
   out_1769822006271652963[89] = 0.0;
   out_1769822006271652963[90] = 0.0;
   out_1769822006271652963[91] = 0.0;
   out_1769822006271652963[92] = 0.0;
   out_1769822006271652963[93] = 0.0;
   out_1769822006271652963[94] = 0.0;
   out_1769822006271652963[95] = 1.0;
   out_1769822006271652963[96] = 0.0;
   out_1769822006271652963[97] = 0.0;
   out_1769822006271652963[98] = 0.0;
   out_1769822006271652963[99] = 0.0;
   out_1769822006271652963[100] = 0.0;
   out_1769822006271652963[101] = 0.0;
   out_1769822006271652963[102] = 0.0;
   out_1769822006271652963[103] = 0.0;
   out_1769822006271652963[104] = 0.0;
   out_1769822006271652963[105] = 0.0;
   out_1769822006271652963[106] = 0.0;
   out_1769822006271652963[107] = 0.0;
   out_1769822006271652963[108] = 0.0;
   out_1769822006271652963[109] = 0.0;
   out_1769822006271652963[110] = 0.0;
   out_1769822006271652963[111] = 0.0;
   out_1769822006271652963[112] = 0.0;
   out_1769822006271652963[113] = 0.0;
   out_1769822006271652963[114] = 1.0;
   out_1769822006271652963[115] = 0.0;
   out_1769822006271652963[116] = 0.0;
   out_1769822006271652963[117] = 0.0;
   out_1769822006271652963[118] = 0.0;
   out_1769822006271652963[119] = 0.0;
   out_1769822006271652963[120] = 0.0;
   out_1769822006271652963[121] = 0.0;
   out_1769822006271652963[122] = 0.0;
   out_1769822006271652963[123] = 0.0;
   out_1769822006271652963[124] = 0.0;
   out_1769822006271652963[125] = 0.0;
   out_1769822006271652963[126] = 0.0;
   out_1769822006271652963[127] = 0.0;
   out_1769822006271652963[128] = 0.0;
   out_1769822006271652963[129] = 0.0;
   out_1769822006271652963[130] = 0.0;
   out_1769822006271652963[131] = 0.0;
   out_1769822006271652963[132] = 0.0;
   out_1769822006271652963[133] = 1.0;
   out_1769822006271652963[134] = 0.0;
   out_1769822006271652963[135] = 0.0;
   out_1769822006271652963[136] = 0.0;
   out_1769822006271652963[137] = 0.0;
   out_1769822006271652963[138] = 0.0;
   out_1769822006271652963[139] = 0.0;
   out_1769822006271652963[140] = 0.0;
   out_1769822006271652963[141] = 0.0;
   out_1769822006271652963[142] = 0.0;
   out_1769822006271652963[143] = 0.0;
   out_1769822006271652963[144] = 0.0;
   out_1769822006271652963[145] = 0.0;
   out_1769822006271652963[146] = 0.0;
   out_1769822006271652963[147] = 0.0;
   out_1769822006271652963[148] = 0.0;
   out_1769822006271652963[149] = 0.0;
   out_1769822006271652963[150] = 0.0;
   out_1769822006271652963[151] = 0.0;
   out_1769822006271652963[152] = 1.0;
   out_1769822006271652963[153] = 0.0;
   out_1769822006271652963[154] = 0.0;
   out_1769822006271652963[155] = 0.0;
   out_1769822006271652963[156] = 0.0;
   out_1769822006271652963[157] = 0.0;
   out_1769822006271652963[158] = 0.0;
   out_1769822006271652963[159] = 0.0;
   out_1769822006271652963[160] = 0.0;
   out_1769822006271652963[161] = 0.0;
   out_1769822006271652963[162] = 0.0;
   out_1769822006271652963[163] = 0.0;
   out_1769822006271652963[164] = 0.0;
   out_1769822006271652963[165] = 0.0;
   out_1769822006271652963[166] = 0.0;
   out_1769822006271652963[167] = 0.0;
   out_1769822006271652963[168] = 0.0;
   out_1769822006271652963[169] = 0.0;
   out_1769822006271652963[170] = 0.0;
   out_1769822006271652963[171] = 1.0;
   out_1769822006271652963[172] = 0.0;
   out_1769822006271652963[173] = 0.0;
   out_1769822006271652963[174] = 0.0;
   out_1769822006271652963[175] = 0.0;
   out_1769822006271652963[176] = 0.0;
   out_1769822006271652963[177] = 0.0;
   out_1769822006271652963[178] = 0.0;
   out_1769822006271652963[179] = 0.0;
   out_1769822006271652963[180] = 0.0;
   out_1769822006271652963[181] = 0.0;
   out_1769822006271652963[182] = 0.0;
   out_1769822006271652963[183] = 0.0;
   out_1769822006271652963[184] = 0.0;
   out_1769822006271652963[185] = 0.0;
   out_1769822006271652963[186] = 0.0;
   out_1769822006271652963[187] = 0.0;
   out_1769822006271652963[188] = 0.0;
   out_1769822006271652963[189] = 0.0;
   out_1769822006271652963[190] = 1.0;
   out_1769822006271652963[191] = 0.0;
   out_1769822006271652963[192] = 0.0;
   out_1769822006271652963[193] = 0.0;
   out_1769822006271652963[194] = 0.0;
   out_1769822006271652963[195] = 0.0;
   out_1769822006271652963[196] = 0.0;
   out_1769822006271652963[197] = 0.0;
   out_1769822006271652963[198] = 0.0;
   out_1769822006271652963[199] = 0.0;
   out_1769822006271652963[200] = 0.0;
   out_1769822006271652963[201] = 0.0;
   out_1769822006271652963[202] = 0.0;
   out_1769822006271652963[203] = 0.0;
   out_1769822006271652963[204] = 0.0;
   out_1769822006271652963[205] = 0.0;
   out_1769822006271652963[206] = 0.0;
   out_1769822006271652963[207] = 0.0;
   out_1769822006271652963[208] = 0.0;
   out_1769822006271652963[209] = 1.0;
   out_1769822006271652963[210] = 0.0;
   out_1769822006271652963[211] = 0.0;
   out_1769822006271652963[212] = 0.0;
   out_1769822006271652963[213] = 0.0;
   out_1769822006271652963[214] = 0.0;
   out_1769822006271652963[215] = 0.0;
   out_1769822006271652963[216] = 0.0;
   out_1769822006271652963[217] = 0.0;
   out_1769822006271652963[218] = 0.0;
   out_1769822006271652963[219] = 0.0;
   out_1769822006271652963[220] = 0.0;
   out_1769822006271652963[221] = 0.0;
   out_1769822006271652963[222] = 0.0;
   out_1769822006271652963[223] = 0.0;
   out_1769822006271652963[224] = 0.0;
   out_1769822006271652963[225] = 0.0;
   out_1769822006271652963[226] = 0.0;
   out_1769822006271652963[227] = 0.0;
   out_1769822006271652963[228] = 1.0;
   out_1769822006271652963[229] = 0.0;
   out_1769822006271652963[230] = 0.0;
   out_1769822006271652963[231] = 0.0;
   out_1769822006271652963[232] = 0.0;
   out_1769822006271652963[233] = 0.0;
   out_1769822006271652963[234] = 0.0;
   out_1769822006271652963[235] = 0.0;
   out_1769822006271652963[236] = 0.0;
   out_1769822006271652963[237] = 0.0;
   out_1769822006271652963[238] = 0.0;
   out_1769822006271652963[239] = 0.0;
   out_1769822006271652963[240] = 0.0;
   out_1769822006271652963[241] = 0.0;
   out_1769822006271652963[242] = 0.0;
   out_1769822006271652963[243] = 0.0;
   out_1769822006271652963[244] = 0.0;
   out_1769822006271652963[245] = 0.0;
   out_1769822006271652963[246] = 0.0;
   out_1769822006271652963[247] = 1.0;
   out_1769822006271652963[248] = 0.0;
   out_1769822006271652963[249] = 0.0;
   out_1769822006271652963[250] = 0.0;
   out_1769822006271652963[251] = 0.0;
   out_1769822006271652963[252] = 0.0;
   out_1769822006271652963[253] = 0.0;
   out_1769822006271652963[254] = 0.0;
   out_1769822006271652963[255] = 0.0;
   out_1769822006271652963[256] = 0.0;
   out_1769822006271652963[257] = 0.0;
   out_1769822006271652963[258] = 0.0;
   out_1769822006271652963[259] = 0.0;
   out_1769822006271652963[260] = 0.0;
   out_1769822006271652963[261] = 0.0;
   out_1769822006271652963[262] = 0.0;
   out_1769822006271652963[263] = 0.0;
   out_1769822006271652963[264] = 0.0;
   out_1769822006271652963[265] = 0.0;
   out_1769822006271652963[266] = 1.0;
   out_1769822006271652963[267] = 0.0;
   out_1769822006271652963[268] = 0.0;
   out_1769822006271652963[269] = 0.0;
   out_1769822006271652963[270] = 0.0;
   out_1769822006271652963[271] = 0.0;
   out_1769822006271652963[272] = 0.0;
   out_1769822006271652963[273] = 0.0;
   out_1769822006271652963[274] = 0.0;
   out_1769822006271652963[275] = 0.0;
   out_1769822006271652963[276] = 0.0;
   out_1769822006271652963[277] = 0.0;
   out_1769822006271652963[278] = 0.0;
   out_1769822006271652963[279] = 0.0;
   out_1769822006271652963[280] = 0.0;
   out_1769822006271652963[281] = 0.0;
   out_1769822006271652963[282] = 0.0;
   out_1769822006271652963[283] = 0.0;
   out_1769822006271652963[284] = 0.0;
   out_1769822006271652963[285] = 1.0;
   out_1769822006271652963[286] = 0.0;
   out_1769822006271652963[287] = 0.0;
   out_1769822006271652963[288] = 0.0;
   out_1769822006271652963[289] = 0.0;
   out_1769822006271652963[290] = 0.0;
   out_1769822006271652963[291] = 0.0;
   out_1769822006271652963[292] = 0.0;
   out_1769822006271652963[293] = 0.0;
   out_1769822006271652963[294] = 0.0;
   out_1769822006271652963[295] = 0.0;
   out_1769822006271652963[296] = 0.0;
   out_1769822006271652963[297] = 0.0;
   out_1769822006271652963[298] = 0.0;
   out_1769822006271652963[299] = 0.0;
   out_1769822006271652963[300] = 0.0;
   out_1769822006271652963[301] = 0.0;
   out_1769822006271652963[302] = 0.0;
   out_1769822006271652963[303] = 0.0;
   out_1769822006271652963[304] = 1.0;
   out_1769822006271652963[305] = 0.0;
   out_1769822006271652963[306] = 0.0;
   out_1769822006271652963[307] = 0.0;
   out_1769822006271652963[308] = 0.0;
   out_1769822006271652963[309] = 0.0;
   out_1769822006271652963[310] = 0.0;
   out_1769822006271652963[311] = 0.0;
   out_1769822006271652963[312] = 0.0;
   out_1769822006271652963[313] = 0.0;
   out_1769822006271652963[314] = 0.0;
   out_1769822006271652963[315] = 0.0;
   out_1769822006271652963[316] = 0.0;
   out_1769822006271652963[317] = 0.0;
   out_1769822006271652963[318] = 0.0;
   out_1769822006271652963[319] = 0.0;
   out_1769822006271652963[320] = 0.0;
   out_1769822006271652963[321] = 0.0;
   out_1769822006271652963[322] = 0.0;
   out_1769822006271652963[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3682245794892299571) {
   out_3682245794892299571[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3682245794892299571[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3682245794892299571[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3682245794892299571[3] = dt*state[12] + state[3];
   out_3682245794892299571[4] = dt*state[13] + state[4];
   out_3682245794892299571[5] = dt*state[14] + state[5];
   out_3682245794892299571[6] = state[6];
   out_3682245794892299571[7] = state[7];
   out_3682245794892299571[8] = state[8];
   out_3682245794892299571[9] = state[9];
   out_3682245794892299571[10] = state[10];
   out_3682245794892299571[11] = state[11];
   out_3682245794892299571[12] = state[12];
   out_3682245794892299571[13] = state[13];
   out_3682245794892299571[14] = state[14];
   out_3682245794892299571[15] = state[15];
   out_3682245794892299571[16] = state[16];
   out_3682245794892299571[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6416188569796928462) {
   out_6416188569796928462[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6416188569796928462[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6416188569796928462[2] = 0;
   out_6416188569796928462[3] = 0;
   out_6416188569796928462[4] = 0;
   out_6416188569796928462[5] = 0;
   out_6416188569796928462[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6416188569796928462[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6416188569796928462[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6416188569796928462[9] = 0;
   out_6416188569796928462[10] = 0;
   out_6416188569796928462[11] = 0;
   out_6416188569796928462[12] = 0;
   out_6416188569796928462[13] = 0;
   out_6416188569796928462[14] = 0;
   out_6416188569796928462[15] = 0;
   out_6416188569796928462[16] = 0;
   out_6416188569796928462[17] = 0;
   out_6416188569796928462[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6416188569796928462[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6416188569796928462[20] = 0;
   out_6416188569796928462[21] = 0;
   out_6416188569796928462[22] = 0;
   out_6416188569796928462[23] = 0;
   out_6416188569796928462[24] = 0;
   out_6416188569796928462[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6416188569796928462[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6416188569796928462[27] = 0;
   out_6416188569796928462[28] = 0;
   out_6416188569796928462[29] = 0;
   out_6416188569796928462[30] = 0;
   out_6416188569796928462[31] = 0;
   out_6416188569796928462[32] = 0;
   out_6416188569796928462[33] = 0;
   out_6416188569796928462[34] = 0;
   out_6416188569796928462[35] = 0;
   out_6416188569796928462[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6416188569796928462[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6416188569796928462[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6416188569796928462[39] = 0;
   out_6416188569796928462[40] = 0;
   out_6416188569796928462[41] = 0;
   out_6416188569796928462[42] = 0;
   out_6416188569796928462[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6416188569796928462[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6416188569796928462[45] = 0;
   out_6416188569796928462[46] = 0;
   out_6416188569796928462[47] = 0;
   out_6416188569796928462[48] = 0;
   out_6416188569796928462[49] = 0;
   out_6416188569796928462[50] = 0;
   out_6416188569796928462[51] = 0;
   out_6416188569796928462[52] = 0;
   out_6416188569796928462[53] = 0;
   out_6416188569796928462[54] = 0;
   out_6416188569796928462[55] = 0;
   out_6416188569796928462[56] = 0;
   out_6416188569796928462[57] = 1;
   out_6416188569796928462[58] = 0;
   out_6416188569796928462[59] = 0;
   out_6416188569796928462[60] = 0;
   out_6416188569796928462[61] = 0;
   out_6416188569796928462[62] = 0;
   out_6416188569796928462[63] = 0;
   out_6416188569796928462[64] = 0;
   out_6416188569796928462[65] = 0;
   out_6416188569796928462[66] = dt;
   out_6416188569796928462[67] = 0;
   out_6416188569796928462[68] = 0;
   out_6416188569796928462[69] = 0;
   out_6416188569796928462[70] = 0;
   out_6416188569796928462[71] = 0;
   out_6416188569796928462[72] = 0;
   out_6416188569796928462[73] = 0;
   out_6416188569796928462[74] = 0;
   out_6416188569796928462[75] = 0;
   out_6416188569796928462[76] = 1;
   out_6416188569796928462[77] = 0;
   out_6416188569796928462[78] = 0;
   out_6416188569796928462[79] = 0;
   out_6416188569796928462[80] = 0;
   out_6416188569796928462[81] = 0;
   out_6416188569796928462[82] = 0;
   out_6416188569796928462[83] = 0;
   out_6416188569796928462[84] = 0;
   out_6416188569796928462[85] = dt;
   out_6416188569796928462[86] = 0;
   out_6416188569796928462[87] = 0;
   out_6416188569796928462[88] = 0;
   out_6416188569796928462[89] = 0;
   out_6416188569796928462[90] = 0;
   out_6416188569796928462[91] = 0;
   out_6416188569796928462[92] = 0;
   out_6416188569796928462[93] = 0;
   out_6416188569796928462[94] = 0;
   out_6416188569796928462[95] = 1;
   out_6416188569796928462[96] = 0;
   out_6416188569796928462[97] = 0;
   out_6416188569796928462[98] = 0;
   out_6416188569796928462[99] = 0;
   out_6416188569796928462[100] = 0;
   out_6416188569796928462[101] = 0;
   out_6416188569796928462[102] = 0;
   out_6416188569796928462[103] = 0;
   out_6416188569796928462[104] = dt;
   out_6416188569796928462[105] = 0;
   out_6416188569796928462[106] = 0;
   out_6416188569796928462[107] = 0;
   out_6416188569796928462[108] = 0;
   out_6416188569796928462[109] = 0;
   out_6416188569796928462[110] = 0;
   out_6416188569796928462[111] = 0;
   out_6416188569796928462[112] = 0;
   out_6416188569796928462[113] = 0;
   out_6416188569796928462[114] = 1;
   out_6416188569796928462[115] = 0;
   out_6416188569796928462[116] = 0;
   out_6416188569796928462[117] = 0;
   out_6416188569796928462[118] = 0;
   out_6416188569796928462[119] = 0;
   out_6416188569796928462[120] = 0;
   out_6416188569796928462[121] = 0;
   out_6416188569796928462[122] = 0;
   out_6416188569796928462[123] = 0;
   out_6416188569796928462[124] = 0;
   out_6416188569796928462[125] = 0;
   out_6416188569796928462[126] = 0;
   out_6416188569796928462[127] = 0;
   out_6416188569796928462[128] = 0;
   out_6416188569796928462[129] = 0;
   out_6416188569796928462[130] = 0;
   out_6416188569796928462[131] = 0;
   out_6416188569796928462[132] = 0;
   out_6416188569796928462[133] = 1;
   out_6416188569796928462[134] = 0;
   out_6416188569796928462[135] = 0;
   out_6416188569796928462[136] = 0;
   out_6416188569796928462[137] = 0;
   out_6416188569796928462[138] = 0;
   out_6416188569796928462[139] = 0;
   out_6416188569796928462[140] = 0;
   out_6416188569796928462[141] = 0;
   out_6416188569796928462[142] = 0;
   out_6416188569796928462[143] = 0;
   out_6416188569796928462[144] = 0;
   out_6416188569796928462[145] = 0;
   out_6416188569796928462[146] = 0;
   out_6416188569796928462[147] = 0;
   out_6416188569796928462[148] = 0;
   out_6416188569796928462[149] = 0;
   out_6416188569796928462[150] = 0;
   out_6416188569796928462[151] = 0;
   out_6416188569796928462[152] = 1;
   out_6416188569796928462[153] = 0;
   out_6416188569796928462[154] = 0;
   out_6416188569796928462[155] = 0;
   out_6416188569796928462[156] = 0;
   out_6416188569796928462[157] = 0;
   out_6416188569796928462[158] = 0;
   out_6416188569796928462[159] = 0;
   out_6416188569796928462[160] = 0;
   out_6416188569796928462[161] = 0;
   out_6416188569796928462[162] = 0;
   out_6416188569796928462[163] = 0;
   out_6416188569796928462[164] = 0;
   out_6416188569796928462[165] = 0;
   out_6416188569796928462[166] = 0;
   out_6416188569796928462[167] = 0;
   out_6416188569796928462[168] = 0;
   out_6416188569796928462[169] = 0;
   out_6416188569796928462[170] = 0;
   out_6416188569796928462[171] = 1;
   out_6416188569796928462[172] = 0;
   out_6416188569796928462[173] = 0;
   out_6416188569796928462[174] = 0;
   out_6416188569796928462[175] = 0;
   out_6416188569796928462[176] = 0;
   out_6416188569796928462[177] = 0;
   out_6416188569796928462[178] = 0;
   out_6416188569796928462[179] = 0;
   out_6416188569796928462[180] = 0;
   out_6416188569796928462[181] = 0;
   out_6416188569796928462[182] = 0;
   out_6416188569796928462[183] = 0;
   out_6416188569796928462[184] = 0;
   out_6416188569796928462[185] = 0;
   out_6416188569796928462[186] = 0;
   out_6416188569796928462[187] = 0;
   out_6416188569796928462[188] = 0;
   out_6416188569796928462[189] = 0;
   out_6416188569796928462[190] = 1;
   out_6416188569796928462[191] = 0;
   out_6416188569796928462[192] = 0;
   out_6416188569796928462[193] = 0;
   out_6416188569796928462[194] = 0;
   out_6416188569796928462[195] = 0;
   out_6416188569796928462[196] = 0;
   out_6416188569796928462[197] = 0;
   out_6416188569796928462[198] = 0;
   out_6416188569796928462[199] = 0;
   out_6416188569796928462[200] = 0;
   out_6416188569796928462[201] = 0;
   out_6416188569796928462[202] = 0;
   out_6416188569796928462[203] = 0;
   out_6416188569796928462[204] = 0;
   out_6416188569796928462[205] = 0;
   out_6416188569796928462[206] = 0;
   out_6416188569796928462[207] = 0;
   out_6416188569796928462[208] = 0;
   out_6416188569796928462[209] = 1;
   out_6416188569796928462[210] = 0;
   out_6416188569796928462[211] = 0;
   out_6416188569796928462[212] = 0;
   out_6416188569796928462[213] = 0;
   out_6416188569796928462[214] = 0;
   out_6416188569796928462[215] = 0;
   out_6416188569796928462[216] = 0;
   out_6416188569796928462[217] = 0;
   out_6416188569796928462[218] = 0;
   out_6416188569796928462[219] = 0;
   out_6416188569796928462[220] = 0;
   out_6416188569796928462[221] = 0;
   out_6416188569796928462[222] = 0;
   out_6416188569796928462[223] = 0;
   out_6416188569796928462[224] = 0;
   out_6416188569796928462[225] = 0;
   out_6416188569796928462[226] = 0;
   out_6416188569796928462[227] = 0;
   out_6416188569796928462[228] = 1;
   out_6416188569796928462[229] = 0;
   out_6416188569796928462[230] = 0;
   out_6416188569796928462[231] = 0;
   out_6416188569796928462[232] = 0;
   out_6416188569796928462[233] = 0;
   out_6416188569796928462[234] = 0;
   out_6416188569796928462[235] = 0;
   out_6416188569796928462[236] = 0;
   out_6416188569796928462[237] = 0;
   out_6416188569796928462[238] = 0;
   out_6416188569796928462[239] = 0;
   out_6416188569796928462[240] = 0;
   out_6416188569796928462[241] = 0;
   out_6416188569796928462[242] = 0;
   out_6416188569796928462[243] = 0;
   out_6416188569796928462[244] = 0;
   out_6416188569796928462[245] = 0;
   out_6416188569796928462[246] = 0;
   out_6416188569796928462[247] = 1;
   out_6416188569796928462[248] = 0;
   out_6416188569796928462[249] = 0;
   out_6416188569796928462[250] = 0;
   out_6416188569796928462[251] = 0;
   out_6416188569796928462[252] = 0;
   out_6416188569796928462[253] = 0;
   out_6416188569796928462[254] = 0;
   out_6416188569796928462[255] = 0;
   out_6416188569796928462[256] = 0;
   out_6416188569796928462[257] = 0;
   out_6416188569796928462[258] = 0;
   out_6416188569796928462[259] = 0;
   out_6416188569796928462[260] = 0;
   out_6416188569796928462[261] = 0;
   out_6416188569796928462[262] = 0;
   out_6416188569796928462[263] = 0;
   out_6416188569796928462[264] = 0;
   out_6416188569796928462[265] = 0;
   out_6416188569796928462[266] = 1;
   out_6416188569796928462[267] = 0;
   out_6416188569796928462[268] = 0;
   out_6416188569796928462[269] = 0;
   out_6416188569796928462[270] = 0;
   out_6416188569796928462[271] = 0;
   out_6416188569796928462[272] = 0;
   out_6416188569796928462[273] = 0;
   out_6416188569796928462[274] = 0;
   out_6416188569796928462[275] = 0;
   out_6416188569796928462[276] = 0;
   out_6416188569796928462[277] = 0;
   out_6416188569796928462[278] = 0;
   out_6416188569796928462[279] = 0;
   out_6416188569796928462[280] = 0;
   out_6416188569796928462[281] = 0;
   out_6416188569796928462[282] = 0;
   out_6416188569796928462[283] = 0;
   out_6416188569796928462[284] = 0;
   out_6416188569796928462[285] = 1;
   out_6416188569796928462[286] = 0;
   out_6416188569796928462[287] = 0;
   out_6416188569796928462[288] = 0;
   out_6416188569796928462[289] = 0;
   out_6416188569796928462[290] = 0;
   out_6416188569796928462[291] = 0;
   out_6416188569796928462[292] = 0;
   out_6416188569796928462[293] = 0;
   out_6416188569796928462[294] = 0;
   out_6416188569796928462[295] = 0;
   out_6416188569796928462[296] = 0;
   out_6416188569796928462[297] = 0;
   out_6416188569796928462[298] = 0;
   out_6416188569796928462[299] = 0;
   out_6416188569796928462[300] = 0;
   out_6416188569796928462[301] = 0;
   out_6416188569796928462[302] = 0;
   out_6416188569796928462[303] = 0;
   out_6416188569796928462[304] = 1;
   out_6416188569796928462[305] = 0;
   out_6416188569796928462[306] = 0;
   out_6416188569796928462[307] = 0;
   out_6416188569796928462[308] = 0;
   out_6416188569796928462[309] = 0;
   out_6416188569796928462[310] = 0;
   out_6416188569796928462[311] = 0;
   out_6416188569796928462[312] = 0;
   out_6416188569796928462[313] = 0;
   out_6416188569796928462[314] = 0;
   out_6416188569796928462[315] = 0;
   out_6416188569796928462[316] = 0;
   out_6416188569796928462[317] = 0;
   out_6416188569796928462[318] = 0;
   out_6416188569796928462[319] = 0;
   out_6416188569796928462[320] = 0;
   out_6416188569796928462[321] = 0;
   out_6416188569796928462[322] = 0;
   out_6416188569796928462[323] = 1;
}
void h_4(double *state, double *unused, double *out_3946175393179573379) {
   out_3946175393179573379[0] = state[6] + state[9];
   out_3946175393179573379[1] = state[7] + state[10];
   out_3946175393179573379[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8555909754417031390) {
   out_8555909754417031390[0] = 0;
   out_8555909754417031390[1] = 0;
   out_8555909754417031390[2] = 0;
   out_8555909754417031390[3] = 0;
   out_8555909754417031390[4] = 0;
   out_8555909754417031390[5] = 0;
   out_8555909754417031390[6] = 1;
   out_8555909754417031390[7] = 0;
   out_8555909754417031390[8] = 0;
   out_8555909754417031390[9] = 1;
   out_8555909754417031390[10] = 0;
   out_8555909754417031390[11] = 0;
   out_8555909754417031390[12] = 0;
   out_8555909754417031390[13] = 0;
   out_8555909754417031390[14] = 0;
   out_8555909754417031390[15] = 0;
   out_8555909754417031390[16] = 0;
   out_8555909754417031390[17] = 0;
   out_8555909754417031390[18] = 0;
   out_8555909754417031390[19] = 0;
   out_8555909754417031390[20] = 0;
   out_8555909754417031390[21] = 0;
   out_8555909754417031390[22] = 0;
   out_8555909754417031390[23] = 0;
   out_8555909754417031390[24] = 0;
   out_8555909754417031390[25] = 1;
   out_8555909754417031390[26] = 0;
   out_8555909754417031390[27] = 0;
   out_8555909754417031390[28] = 1;
   out_8555909754417031390[29] = 0;
   out_8555909754417031390[30] = 0;
   out_8555909754417031390[31] = 0;
   out_8555909754417031390[32] = 0;
   out_8555909754417031390[33] = 0;
   out_8555909754417031390[34] = 0;
   out_8555909754417031390[35] = 0;
   out_8555909754417031390[36] = 0;
   out_8555909754417031390[37] = 0;
   out_8555909754417031390[38] = 0;
   out_8555909754417031390[39] = 0;
   out_8555909754417031390[40] = 0;
   out_8555909754417031390[41] = 0;
   out_8555909754417031390[42] = 0;
   out_8555909754417031390[43] = 0;
   out_8555909754417031390[44] = 1;
   out_8555909754417031390[45] = 0;
   out_8555909754417031390[46] = 0;
   out_8555909754417031390[47] = 1;
   out_8555909754417031390[48] = 0;
   out_8555909754417031390[49] = 0;
   out_8555909754417031390[50] = 0;
   out_8555909754417031390[51] = 0;
   out_8555909754417031390[52] = 0;
   out_8555909754417031390[53] = 0;
}
void h_10(double *state, double *unused, double *out_5944902558118720750) {
   out_5944902558118720750[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5944902558118720750[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5944902558118720750[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8520225216204946224) {
   out_8520225216204946224[0] = 0;
   out_8520225216204946224[1] = 9.8100000000000005*cos(state[1]);
   out_8520225216204946224[2] = 0;
   out_8520225216204946224[3] = 0;
   out_8520225216204946224[4] = -state[8];
   out_8520225216204946224[5] = state[7];
   out_8520225216204946224[6] = 0;
   out_8520225216204946224[7] = state[5];
   out_8520225216204946224[8] = -state[4];
   out_8520225216204946224[9] = 0;
   out_8520225216204946224[10] = 0;
   out_8520225216204946224[11] = 0;
   out_8520225216204946224[12] = 1;
   out_8520225216204946224[13] = 0;
   out_8520225216204946224[14] = 0;
   out_8520225216204946224[15] = 1;
   out_8520225216204946224[16] = 0;
   out_8520225216204946224[17] = 0;
   out_8520225216204946224[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8520225216204946224[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8520225216204946224[20] = 0;
   out_8520225216204946224[21] = state[8];
   out_8520225216204946224[22] = 0;
   out_8520225216204946224[23] = -state[6];
   out_8520225216204946224[24] = -state[5];
   out_8520225216204946224[25] = 0;
   out_8520225216204946224[26] = state[3];
   out_8520225216204946224[27] = 0;
   out_8520225216204946224[28] = 0;
   out_8520225216204946224[29] = 0;
   out_8520225216204946224[30] = 0;
   out_8520225216204946224[31] = 1;
   out_8520225216204946224[32] = 0;
   out_8520225216204946224[33] = 0;
   out_8520225216204946224[34] = 1;
   out_8520225216204946224[35] = 0;
   out_8520225216204946224[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8520225216204946224[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8520225216204946224[38] = 0;
   out_8520225216204946224[39] = -state[7];
   out_8520225216204946224[40] = state[6];
   out_8520225216204946224[41] = 0;
   out_8520225216204946224[42] = state[4];
   out_8520225216204946224[43] = -state[3];
   out_8520225216204946224[44] = 0;
   out_8520225216204946224[45] = 0;
   out_8520225216204946224[46] = 0;
   out_8520225216204946224[47] = 0;
   out_8520225216204946224[48] = 0;
   out_8520225216204946224[49] = 0;
   out_8520225216204946224[50] = 1;
   out_8520225216204946224[51] = 0;
   out_8520225216204946224[52] = 0;
   out_8520225216204946224[53] = 1;
}
void h_13(double *state, double *unused, double *out_7589097687401936246) {
   out_7589097687401936246[0] = state[3];
   out_7589097687401936246[1] = state[4];
   out_7589097687401936246[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7991307834735187286) {
   out_7991307834735187286[0] = 0;
   out_7991307834735187286[1] = 0;
   out_7991307834735187286[2] = 0;
   out_7991307834735187286[3] = 1;
   out_7991307834735187286[4] = 0;
   out_7991307834735187286[5] = 0;
   out_7991307834735187286[6] = 0;
   out_7991307834735187286[7] = 0;
   out_7991307834735187286[8] = 0;
   out_7991307834735187286[9] = 0;
   out_7991307834735187286[10] = 0;
   out_7991307834735187286[11] = 0;
   out_7991307834735187286[12] = 0;
   out_7991307834735187286[13] = 0;
   out_7991307834735187286[14] = 0;
   out_7991307834735187286[15] = 0;
   out_7991307834735187286[16] = 0;
   out_7991307834735187286[17] = 0;
   out_7991307834735187286[18] = 0;
   out_7991307834735187286[19] = 0;
   out_7991307834735187286[20] = 0;
   out_7991307834735187286[21] = 0;
   out_7991307834735187286[22] = 1;
   out_7991307834735187286[23] = 0;
   out_7991307834735187286[24] = 0;
   out_7991307834735187286[25] = 0;
   out_7991307834735187286[26] = 0;
   out_7991307834735187286[27] = 0;
   out_7991307834735187286[28] = 0;
   out_7991307834735187286[29] = 0;
   out_7991307834735187286[30] = 0;
   out_7991307834735187286[31] = 0;
   out_7991307834735187286[32] = 0;
   out_7991307834735187286[33] = 0;
   out_7991307834735187286[34] = 0;
   out_7991307834735187286[35] = 0;
   out_7991307834735187286[36] = 0;
   out_7991307834735187286[37] = 0;
   out_7991307834735187286[38] = 0;
   out_7991307834735187286[39] = 0;
   out_7991307834735187286[40] = 0;
   out_7991307834735187286[41] = 1;
   out_7991307834735187286[42] = 0;
   out_7991307834735187286[43] = 0;
   out_7991307834735187286[44] = 0;
   out_7991307834735187286[45] = 0;
   out_7991307834735187286[46] = 0;
   out_7991307834735187286[47] = 0;
   out_7991307834735187286[48] = 0;
   out_7991307834735187286[49] = 0;
   out_7991307834735187286[50] = 0;
   out_7991307834735187286[51] = 0;
   out_7991307834735187286[52] = 0;
   out_7991307834735187286[53] = 0;
}
void h_14(double *state, double *unused, double *out_8590165393869089493) {
   out_8590165393869089493[0] = state[6];
   out_8590165393869089493[1] = state[7];
   out_8590165393869089493[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6808045886997147930) {
   out_6808045886997147930[0] = 0;
   out_6808045886997147930[1] = 0;
   out_6808045886997147930[2] = 0;
   out_6808045886997147930[3] = 0;
   out_6808045886997147930[4] = 0;
   out_6808045886997147930[5] = 0;
   out_6808045886997147930[6] = 1;
   out_6808045886997147930[7] = 0;
   out_6808045886997147930[8] = 0;
   out_6808045886997147930[9] = 0;
   out_6808045886997147930[10] = 0;
   out_6808045886997147930[11] = 0;
   out_6808045886997147930[12] = 0;
   out_6808045886997147930[13] = 0;
   out_6808045886997147930[14] = 0;
   out_6808045886997147930[15] = 0;
   out_6808045886997147930[16] = 0;
   out_6808045886997147930[17] = 0;
   out_6808045886997147930[18] = 0;
   out_6808045886997147930[19] = 0;
   out_6808045886997147930[20] = 0;
   out_6808045886997147930[21] = 0;
   out_6808045886997147930[22] = 0;
   out_6808045886997147930[23] = 0;
   out_6808045886997147930[24] = 0;
   out_6808045886997147930[25] = 1;
   out_6808045886997147930[26] = 0;
   out_6808045886997147930[27] = 0;
   out_6808045886997147930[28] = 0;
   out_6808045886997147930[29] = 0;
   out_6808045886997147930[30] = 0;
   out_6808045886997147930[31] = 0;
   out_6808045886997147930[32] = 0;
   out_6808045886997147930[33] = 0;
   out_6808045886997147930[34] = 0;
   out_6808045886997147930[35] = 0;
   out_6808045886997147930[36] = 0;
   out_6808045886997147930[37] = 0;
   out_6808045886997147930[38] = 0;
   out_6808045886997147930[39] = 0;
   out_6808045886997147930[40] = 0;
   out_6808045886997147930[41] = 0;
   out_6808045886997147930[42] = 0;
   out_6808045886997147930[43] = 0;
   out_6808045886997147930[44] = 1;
   out_6808045886997147930[45] = 0;
   out_6808045886997147930[46] = 0;
   out_6808045886997147930[47] = 0;
   out_6808045886997147930[48] = 0;
   out_6808045886997147930[49] = 0;
   out_6808045886997147930[50] = 0;
   out_6808045886997147930[51] = 0;
   out_6808045886997147930[52] = 0;
   out_6808045886997147930[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3110110397444316056) {
  err_fun(nom_x, delta_x, out_3110110397444316056);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7562200131514181649) {
  inv_err_fun(nom_x, true_x, out_7562200131514181649);
}
void pose_H_mod_fun(double *state, double *out_1769822006271652963) {
  H_mod_fun(state, out_1769822006271652963);
}
void pose_f_fun(double *state, double dt, double *out_3682245794892299571) {
  f_fun(state,  dt, out_3682245794892299571);
}
void pose_F_fun(double *state, double dt, double *out_6416188569796928462) {
  F_fun(state,  dt, out_6416188569796928462);
}
void pose_h_4(double *state, double *unused, double *out_3946175393179573379) {
  h_4(state, unused, out_3946175393179573379);
}
void pose_H_4(double *state, double *unused, double *out_8555909754417031390) {
  H_4(state, unused, out_8555909754417031390);
}
void pose_h_10(double *state, double *unused, double *out_5944902558118720750) {
  h_10(state, unused, out_5944902558118720750);
}
void pose_H_10(double *state, double *unused, double *out_8520225216204946224) {
  H_10(state, unused, out_8520225216204946224);
}
void pose_h_13(double *state, double *unused, double *out_7589097687401936246) {
  h_13(state, unused, out_7589097687401936246);
}
void pose_H_13(double *state, double *unused, double *out_7991307834735187286) {
  H_13(state, unused, out_7991307834735187286);
}
void pose_h_14(double *state, double *unused, double *out_8590165393869089493) {
  h_14(state, unused, out_8590165393869089493);
}
void pose_H_14(double *state, double *unused, double *out_6808045886997147930) {
  H_14(state, unused, out_6808045886997147930);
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
