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
void err_fun(double *nom_x, double *delta_x, double *out_8471790710828161548) {
   out_8471790710828161548[0] = delta_x[0] + nom_x[0];
   out_8471790710828161548[1] = delta_x[1] + nom_x[1];
   out_8471790710828161548[2] = delta_x[2] + nom_x[2];
   out_8471790710828161548[3] = delta_x[3] + nom_x[3];
   out_8471790710828161548[4] = delta_x[4] + nom_x[4];
   out_8471790710828161548[5] = delta_x[5] + nom_x[5];
   out_8471790710828161548[6] = delta_x[6] + nom_x[6];
   out_8471790710828161548[7] = delta_x[7] + nom_x[7];
   out_8471790710828161548[8] = delta_x[8] + nom_x[8];
   out_8471790710828161548[9] = delta_x[9] + nom_x[9];
   out_8471790710828161548[10] = delta_x[10] + nom_x[10];
   out_8471790710828161548[11] = delta_x[11] + nom_x[11];
   out_8471790710828161548[12] = delta_x[12] + nom_x[12];
   out_8471790710828161548[13] = delta_x[13] + nom_x[13];
   out_8471790710828161548[14] = delta_x[14] + nom_x[14];
   out_8471790710828161548[15] = delta_x[15] + nom_x[15];
   out_8471790710828161548[16] = delta_x[16] + nom_x[16];
   out_8471790710828161548[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7250334496104829026) {
   out_7250334496104829026[0] = -nom_x[0] + true_x[0];
   out_7250334496104829026[1] = -nom_x[1] + true_x[1];
   out_7250334496104829026[2] = -nom_x[2] + true_x[2];
   out_7250334496104829026[3] = -nom_x[3] + true_x[3];
   out_7250334496104829026[4] = -nom_x[4] + true_x[4];
   out_7250334496104829026[5] = -nom_x[5] + true_x[5];
   out_7250334496104829026[6] = -nom_x[6] + true_x[6];
   out_7250334496104829026[7] = -nom_x[7] + true_x[7];
   out_7250334496104829026[8] = -nom_x[8] + true_x[8];
   out_7250334496104829026[9] = -nom_x[9] + true_x[9];
   out_7250334496104829026[10] = -nom_x[10] + true_x[10];
   out_7250334496104829026[11] = -nom_x[11] + true_x[11];
   out_7250334496104829026[12] = -nom_x[12] + true_x[12];
   out_7250334496104829026[13] = -nom_x[13] + true_x[13];
   out_7250334496104829026[14] = -nom_x[14] + true_x[14];
   out_7250334496104829026[15] = -nom_x[15] + true_x[15];
   out_7250334496104829026[16] = -nom_x[16] + true_x[16];
   out_7250334496104829026[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_7324418550738419890) {
   out_7324418550738419890[0] = 1.0;
   out_7324418550738419890[1] = 0.0;
   out_7324418550738419890[2] = 0.0;
   out_7324418550738419890[3] = 0.0;
   out_7324418550738419890[4] = 0.0;
   out_7324418550738419890[5] = 0.0;
   out_7324418550738419890[6] = 0.0;
   out_7324418550738419890[7] = 0.0;
   out_7324418550738419890[8] = 0.0;
   out_7324418550738419890[9] = 0.0;
   out_7324418550738419890[10] = 0.0;
   out_7324418550738419890[11] = 0.0;
   out_7324418550738419890[12] = 0.0;
   out_7324418550738419890[13] = 0.0;
   out_7324418550738419890[14] = 0.0;
   out_7324418550738419890[15] = 0.0;
   out_7324418550738419890[16] = 0.0;
   out_7324418550738419890[17] = 0.0;
   out_7324418550738419890[18] = 0.0;
   out_7324418550738419890[19] = 1.0;
   out_7324418550738419890[20] = 0.0;
   out_7324418550738419890[21] = 0.0;
   out_7324418550738419890[22] = 0.0;
   out_7324418550738419890[23] = 0.0;
   out_7324418550738419890[24] = 0.0;
   out_7324418550738419890[25] = 0.0;
   out_7324418550738419890[26] = 0.0;
   out_7324418550738419890[27] = 0.0;
   out_7324418550738419890[28] = 0.0;
   out_7324418550738419890[29] = 0.0;
   out_7324418550738419890[30] = 0.0;
   out_7324418550738419890[31] = 0.0;
   out_7324418550738419890[32] = 0.0;
   out_7324418550738419890[33] = 0.0;
   out_7324418550738419890[34] = 0.0;
   out_7324418550738419890[35] = 0.0;
   out_7324418550738419890[36] = 0.0;
   out_7324418550738419890[37] = 0.0;
   out_7324418550738419890[38] = 1.0;
   out_7324418550738419890[39] = 0.0;
   out_7324418550738419890[40] = 0.0;
   out_7324418550738419890[41] = 0.0;
   out_7324418550738419890[42] = 0.0;
   out_7324418550738419890[43] = 0.0;
   out_7324418550738419890[44] = 0.0;
   out_7324418550738419890[45] = 0.0;
   out_7324418550738419890[46] = 0.0;
   out_7324418550738419890[47] = 0.0;
   out_7324418550738419890[48] = 0.0;
   out_7324418550738419890[49] = 0.0;
   out_7324418550738419890[50] = 0.0;
   out_7324418550738419890[51] = 0.0;
   out_7324418550738419890[52] = 0.0;
   out_7324418550738419890[53] = 0.0;
   out_7324418550738419890[54] = 0.0;
   out_7324418550738419890[55] = 0.0;
   out_7324418550738419890[56] = 0.0;
   out_7324418550738419890[57] = 1.0;
   out_7324418550738419890[58] = 0.0;
   out_7324418550738419890[59] = 0.0;
   out_7324418550738419890[60] = 0.0;
   out_7324418550738419890[61] = 0.0;
   out_7324418550738419890[62] = 0.0;
   out_7324418550738419890[63] = 0.0;
   out_7324418550738419890[64] = 0.0;
   out_7324418550738419890[65] = 0.0;
   out_7324418550738419890[66] = 0.0;
   out_7324418550738419890[67] = 0.0;
   out_7324418550738419890[68] = 0.0;
   out_7324418550738419890[69] = 0.0;
   out_7324418550738419890[70] = 0.0;
   out_7324418550738419890[71] = 0.0;
   out_7324418550738419890[72] = 0.0;
   out_7324418550738419890[73] = 0.0;
   out_7324418550738419890[74] = 0.0;
   out_7324418550738419890[75] = 0.0;
   out_7324418550738419890[76] = 1.0;
   out_7324418550738419890[77] = 0.0;
   out_7324418550738419890[78] = 0.0;
   out_7324418550738419890[79] = 0.0;
   out_7324418550738419890[80] = 0.0;
   out_7324418550738419890[81] = 0.0;
   out_7324418550738419890[82] = 0.0;
   out_7324418550738419890[83] = 0.0;
   out_7324418550738419890[84] = 0.0;
   out_7324418550738419890[85] = 0.0;
   out_7324418550738419890[86] = 0.0;
   out_7324418550738419890[87] = 0.0;
   out_7324418550738419890[88] = 0.0;
   out_7324418550738419890[89] = 0.0;
   out_7324418550738419890[90] = 0.0;
   out_7324418550738419890[91] = 0.0;
   out_7324418550738419890[92] = 0.0;
   out_7324418550738419890[93] = 0.0;
   out_7324418550738419890[94] = 0.0;
   out_7324418550738419890[95] = 1.0;
   out_7324418550738419890[96] = 0.0;
   out_7324418550738419890[97] = 0.0;
   out_7324418550738419890[98] = 0.0;
   out_7324418550738419890[99] = 0.0;
   out_7324418550738419890[100] = 0.0;
   out_7324418550738419890[101] = 0.0;
   out_7324418550738419890[102] = 0.0;
   out_7324418550738419890[103] = 0.0;
   out_7324418550738419890[104] = 0.0;
   out_7324418550738419890[105] = 0.0;
   out_7324418550738419890[106] = 0.0;
   out_7324418550738419890[107] = 0.0;
   out_7324418550738419890[108] = 0.0;
   out_7324418550738419890[109] = 0.0;
   out_7324418550738419890[110] = 0.0;
   out_7324418550738419890[111] = 0.0;
   out_7324418550738419890[112] = 0.0;
   out_7324418550738419890[113] = 0.0;
   out_7324418550738419890[114] = 1.0;
   out_7324418550738419890[115] = 0.0;
   out_7324418550738419890[116] = 0.0;
   out_7324418550738419890[117] = 0.0;
   out_7324418550738419890[118] = 0.0;
   out_7324418550738419890[119] = 0.0;
   out_7324418550738419890[120] = 0.0;
   out_7324418550738419890[121] = 0.0;
   out_7324418550738419890[122] = 0.0;
   out_7324418550738419890[123] = 0.0;
   out_7324418550738419890[124] = 0.0;
   out_7324418550738419890[125] = 0.0;
   out_7324418550738419890[126] = 0.0;
   out_7324418550738419890[127] = 0.0;
   out_7324418550738419890[128] = 0.0;
   out_7324418550738419890[129] = 0.0;
   out_7324418550738419890[130] = 0.0;
   out_7324418550738419890[131] = 0.0;
   out_7324418550738419890[132] = 0.0;
   out_7324418550738419890[133] = 1.0;
   out_7324418550738419890[134] = 0.0;
   out_7324418550738419890[135] = 0.0;
   out_7324418550738419890[136] = 0.0;
   out_7324418550738419890[137] = 0.0;
   out_7324418550738419890[138] = 0.0;
   out_7324418550738419890[139] = 0.0;
   out_7324418550738419890[140] = 0.0;
   out_7324418550738419890[141] = 0.0;
   out_7324418550738419890[142] = 0.0;
   out_7324418550738419890[143] = 0.0;
   out_7324418550738419890[144] = 0.0;
   out_7324418550738419890[145] = 0.0;
   out_7324418550738419890[146] = 0.0;
   out_7324418550738419890[147] = 0.0;
   out_7324418550738419890[148] = 0.0;
   out_7324418550738419890[149] = 0.0;
   out_7324418550738419890[150] = 0.0;
   out_7324418550738419890[151] = 0.0;
   out_7324418550738419890[152] = 1.0;
   out_7324418550738419890[153] = 0.0;
   out_7324418550738419890[154] = 0.0;
   out_7324418550738419890[155] = 0.0;
   out_7324418550738419890[156] = 0.0;
   out_7324418550738419890[157] = 0.0;
   out_7324418550738419890[158] = 0.0;
   out_7324418550738419890[159] = 0.0;
   out_7324418550738419890[160] = 0.0;
   out_7324418550738419890[161] = 0.0;
   out_7324418550738419890[162] = 0.0;
   out_7324418550738419890[163] = 0.0;
   out_7324418550738419890[164] = 0.0;
   out_7324418550738419890[165] = 0.0;
   out_7324418550738419890[166] = 0.0;
   out_7324418550738419890[167] = 0.0;
   out_7324418550738419890[168] = 0.0;
   out_7324418550738419890[169] = 0.0;
   out_7324418550738419890[170] = 0.0;
   out_7324418550738419890[171] = 1.0;
   out_7324418550738419890[172] = 0.0;
   out_7324418550738419890[173] = 0.0;
   out_7324418550738419890[174] = 0.0;
   out_7324418550738419890[175] = 0.0;
   out_7324418550738419890[176] = 0.0;
   out_7324418550738419890[177] = 0.0;
   out_7324418550738419890[178] = 0.0;
   out_7324418550738419890[179] = 0.0;
   out_7324418550738419890[180] = 0.0;
   out_7324418550738419890[181] = 0.0;
   out_7324418550738419890[182] = 0.0;
   out_7324418550738419890[183] = 0.0;
   out_7324418550738419890[184] = 0.0;
   out_7324418550738419890[185] = 0.0;
   out_7324418550738419890[186] = 0.0;
   out_7324418550738419890[187] = 0.0;
   out_7324418550738419890[188] = 0.0;
   out_7324418550738419890[189] = 0.0;
   out_7324418550738419890[190] = 1.0;
   out_7324418550738419890[191] = 0.0;
   out_7324418550738419890[192] = 0.0;
   out_7324418550738419890[193] = 0.0;
   out_7324418550738419890[194] = 0.0;
   out_7324418550738419890[195] = 0.0;
   out_7324418550738419890[196] = 0.0;
   out_7324418550738419890[197] = 0.0;
   out_7324418550738419890[198] = 0.0;
   out_7324418550738419890[199] = 0.0;
   out_7324418550738419890[200] = 0.0;
   out_7324418550738419890[201] = 0.0;
   out_7324418550738419890[202] = 0.0;
   out_7324418550738419890[203] = 0.0;
   out_7324418550738419890[204] = 0.0;
   out_7324418550738419890[205] = 0.0;
   out_7324418550738419890[206] = 0.0;
   out_7324418550738419890[207] = 0.0;
   out_7324418550738419890[208] = 0.0;
   out_7324418550738419890[209] = 1.0;
   out_7324418550738419890[210] = 0.0;
   out_7324418550738419890[211] = 0.0;
   out_7324418550738419890[212] = 0.0;
   out_7324418550738419890[213] = 0.0;
   out_7324418550738419890[214] = 0.0;
   out_7324418550738419890[215] = 0.0;
   out_7324418550738419890[216] = 0.0;
   out_7324418550738419890[217] = 0.0;
   out_7324418550738419890[218] = 0.0;
   out_7324418550738419890[219] = 0.0;
   out_7324418550738419890[220] = 0.0;
   out_7324418550738419890[221] = 0.0;
   out_7324418550738419890[222] = 0.0;
   out_7324418550738419890[223] = 0.0;
   out_7324418550738419890[224] = 0.0;
   out_7324418550738419890[225] = 0.0;
   out_7324418550738419890[226] = 0.0;
   out_7324418550738419890[227] = 0.0;
   out_7324418550738419890[228] = 1.0;
   out_7324418550738419890[229] = 0.0;
   out_7324418550738419890[230] = 0.0;
   out_7324418550738419890[231] = 0.0;
   out_7324418550738419890[232] = 0.0;
   out_7324418550738419890[233] = 0.0;
   out_7324418550738419890[234] = 0.0;
   out_7324418550738419890[235] = 0.0;
   out_7324418550738419890[236] = 0.0;
   out_7324418550738419890[237] = 0.0;
   out_7324418550738419890[238] = 0.0;
   out_7324418550738419890[239] = 0.0;
   out_7324418550738419890[240] = 0.0;
   out_7324418550738419890[241] = 0.0;
   out_7324418550738419890[242] = 0.0;
   out_7324418550738419890[243] = 0.0;
   out_7324418550738419890[244] = 0.0;
   out_7324418550738419890[245] = 0.0;
   out_7324418550738419890[246] = 0.0;
   out_7324418550738419890[247] = 1.0;
   out_7324418550738419890[248] = 0.0;
   out_7324418550738419890[249] = 0.0;
   out_7324418550738419890[250] = 0.0;
   out_7324418550738419890[251] = 0.0;
   out_7324418550738419890[252] = 0.0;
   out_7324418550738419890[253] = 0.0;
   out_7324418550738419890[254] = 0.0;
   out_7324418550738419890[255] = 0.0;
   out_7324418550738419890[256] = 0.0;
   out_7324418550738419890[257] = 0.0;
   out_7324418550738419890[258] = 0.0;
   out_7324418550738419890[259] = 0.0;
   out_7324418550738419890[260] = 0.0;
   out_7324418550738419890[261] = 0.0;
   out_7324418550738419890[262] = 0.0;
   out_7324418550738419890[263] = 0.0;
   out_7324418550738419890[264] = 0.0;
   out_7324418550738419890[265] = 0.0;
   out_7324418550738419890[266] = 1.0;
   out_7324418550738419890[267] = 0.0;
   out_7324418550738419890[268] = 0.0;
   out_7324418550738419890[269] = 0.0;
   out_7324418550738419890[270] = 0.0;
   out_7324418550738419890[271] = 0.0;
   out_7324418550738419890[272] = 0.0;
   out_7324418550738419890[273] = 0.0;
   out_7324418550738419890[274] = 0.0;
   out_7324418550738419890[275] = 0.0;
   out_7324418550738419890[276] = 0.0;
   out_7324418550738419890[277] = 0.0;
   out_7324418550738419890[278] = 0.0;
   out_7324418550738419890[279] = 0.0;
   out_7324418550738419890[280] = 0.0;
   out_7324418550738419890[281] = 0.0;
   out_7324418550738419890[282] = 0.0;
   out_7324418550738419890[283] = 0.0;
   out_7324418550738419890[284] = 0.0;
   out_7324418550738419890[285] = 1.0;
   out_7324418550738419890[286] = 0.0;
   out_7324418550738419890[287] = 0.0;
   out_7324418550738419890[288] = 0.0;
   out_7324418550738419890[289] = 0.0;
   out_7324418550738419890[290] = 0.0;
   out_7324418550738419890[291] = 0.0;
   out_7324418550738419890[292] = 0.0;
   out_7324418550738419890[293] = 0.0;
   out_7324418550738419890[294] = 0.0;
   out_7324418550738419890[295] = 0.0;
   out_7324418550738419890[296] = 0.0;
   out_7324418550738419890[297] = 0.0;
   out_7324418550738419890[298] = 0.0;
   out_7324418550738419890[299] = 0.0;
   out_7324418550738419890[300] = 0.0;
   out_7324418550738419890[301] = 0.0;
   out_7324418550738419890[302] = 0.0;
   out_7324418550738419890[303] = 0.0;
   out_7324418550738419890[304] = 1.0;
   out_7324418550738419890[305] = 0.0;
   out_7324418550738419890[306] = 0.0;
   out_7324418550738419890[307] = 0.0;
   out_7324418550738419890[308] = 0.0;
   out_7324418550738419890[309] = 0.0;
   out_7324418550738419890[310] = 0.0;
   out_7324418550738419890[311] = 0.0;
   out_7324418550738419890[312] = 0.0;
   out_7324418550738419890[313] = 0.0;
   out_7324418550738419890[314] = 0.0;
   out_7324418550738419890[315] = 0.0;
   out_7324418550738419890[316] = 0.0;
   out_7324418550738419890[317] = 0.0;
   out_7324418550738419890[318] = 0.0;
   out_7324418550738419890[319] = 0.0;
   out_7324418550738419890[320] = 0.0;
   out_7324418550738419890[321] = 0.0;
   out_7324418550738419890[322] = 0.0;
   out_7324418550738419890[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_659431435586813424) {
   out_659431435586813424[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_659431435586813424[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_659431435586813424[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_659431435586813424[3] = dt*state[12] + state[3];
   out_659431435586813424[4] = dt*state[13] + state[4];
   out_659431435586813424[5] = dt*state[14] + state[5];
   out_659431435586813424[6] = state[6];
   out_659431435586813424[7] = state[7];
   out_659431435586813424[8] = state[8];
   out_659431435586813424[9] = state[9];
   out_659431435586813424[10] = state[10];
   out_659431435586813424[11] = state[11];
   out_659431435586813424[12] = state[12];
   out_659431435586813424[13] = state[13];
   out_659431435586813424[14] = state[14];
   out_659431435586813424[15] = state[15];
   out_659431435586813424[16] = state[16];
   out_659431435586813424[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7987813158640297602) {
   out_7987813158640297602[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7987813158640297602[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7987813158640297602[2] = 0;
   out_7987813158640297602[3] = 0;
   out_7987813158640297602[4] = 0;
   out_7987813158640297602[5] = 0;
   out_7987813158640297602[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7987813158640297602[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7987813158640297602[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7987813158640297602[9] = 0;
   out_7987813158640297602[10] = 0;
   out_7987813158640297602[11] = 0;
   out_7987813158640297602[12] = 0;
   out_7987813158640297602[13] = 0;
   out_7987813158640297602[14] = 0;
   out_7987813158640297602[15] = 0;
   out_7987813158640297602[16] = 0;
   out_7987813158640297602[17] = 0;
   out_7987813158640297602[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7987813158640297602[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7987813158640297602[20] = 0;
   out_7987813158640297602[21] = 0;
   out_7987813158640297602[22] = 0;
   out_7987813158640297602[23] = 0;
   out_7987813158640297602[24] = 0;
   out_7987813158640297602[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7987813158640297602[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7987813158640297602[27] = 0;
   out_7987813158640297602[28] = 0;
   out_7987813158640297602[29] = 0;
   out_7987813158640297602[30] = 0;
   out_7987813158640297602[31] = 0;
   out_7987813158640297602[32] = 0;
   out_7987813158640297602[33] = 0;
   out_7987813158640297602[34] = 0;
   out_7987813158640297602[35] = 0;
   out_7987813158640297602[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7987813158640297602[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7987813158640297602[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7987813158640297602[39] = 0;
   out_7987813158640297602[40] = 0;
   out_7987813158640297602[41] = 0;
   out_7987813158640297602[42] = 0;
   out_7987813158640297602[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7987813158640297602[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7987813158640297602[45] = 0;
   out_7987813158640297602[46] = 0;
   out_7987813158640297602[47] = 0;
   out_7987813158640297602[48] = 0;
   out_7987813158640297602[49] = 0;
   out_7987813158640297602[50] = 0;
   out_7987813158640297602[51] = 0;
   out_7987813158640297602[52] = 0;
   out_7987813158640297602[53] = 0;
   out_7987813158640297602[54] = 0;
   out_7987813158640297602[55] = 0;
   out_7987813158640297602[56] = 0;
   out_7987813158640297602[57] = 1;
   out_7987813158640297602[58] = 0;
   out_7987813158640297602[59] = 0;
   out_7987813158640297602[60] = 0;
   out_7987813158640297602[61] = 0;
   out_7987813158640297602[62] = 0;
   out_7987813158640297602[63] = 0;
   out_7987813158640297602[64] = 0;
   out_7987813158640297602[65] = 0;
   out_7987813158640297602[66] = dt;
   out_7987813158640297602[67] = 0;
   out_7987813158640297602[68] = 0;
   out_7987813158640297602[69] = 0;
   out_7987813158640297602[70] = 0;
   out_7987813158640297602[71] = 0;
   out_7987813158640297602[72] = 0;
   out_7987813158640297602[73] = 0;
   out_7987813158640297602[74] = 0;
   out_7987813158640297602[75] = 0;
   out_7987813158640297602[76] = 1;
   out_7987813158640297602[77] = 0;
   out_7987813158640297602[78] = 0;
   out_7987813158640297602[79] = 0;
   out_7987813158640297602[80] = 0;
   out_7987813158640297602[81] = 0;
   out_7987813158640297602[82] = 0;
   out_7987813158640297602[83] = 0;
   out_7987813158640297602[84] = 0;
   out_7987813158640297602[85] = dt;
   out_7987813158640297602[86] = 0;
   out_7987813158640297602[87] = 0;
   out_7987813158640297602[88] = 0;
   out_7987813158640297602[89] = 0;
   out_7987813158640297602[90] = 0;
   out_7987813158640297602[91] = 0;
   out_7987813158640297602[92] = 0;
   out_7987813158640297602[93] = 0;
   out_7987813158640297602[94] = 0;
   out_7987813158640297602[95] = 1;
   out_7987813158640297602[96] = 0;
   out_7987813158640297602[97] = 0;
   out_7987813158640297602[98] = 0;
   out_7987813158640297602[99] = 0;
   out_7987813158640297602[100] = 0;
   out_7987813158640297602[101] = 0;
   out_7987813158640297602[102] = 0;
   out_7987813158640297602[103] = 0;
   out_7987813158640297602[104] = dt;
   out_7987813158640297602[105] = 0;
   out_7987813158640297602[106] = 0;
   out_7987813158640297602[107] = 0;
   out_7987813158640297602[108] = 0;
   out_7987813158640297602[109] = 0;
   out_7987813158640297602[110] = 0;
   out_7987813158640297602[111] = 0;
   out_7987813158640297602[112] = 0;
   out_7987813158640297602[113] = 0;
   out_7987813158640297602[114] = 1;
   out_7987813158640297602[115] = 0;
   out_7987813158640297602[116] = 0;
   out_7987813158640297602[117] = 0;
   out_7987813158640297602[118] = 0;
   out_7987813158640297602[119] = 0;
   out_7987813158640297602[120] = 0;
   out_7987813158640297602[121] = 0;
   out_7987813158640297602[122] = 0;
   out_7987813158640297602[123] = 0;
   out_7987813158640297602[124] = 0;
   out_7987813158640297602[125] = 0;
   out_7987813158640297602[126] = 0;
   out_7987813158640297602[127] = 0;
   out_7987813158640297602[128] = 0;
   out_7987813158640297602[129] = 0;
   out_7987813158640297602[130] = 0;
   out_7987813158640297602[131] = 0;
   out_7987813158640297602[132] = 0;
   out_7987813158640297602[133] = 1;
   out_7987813158640297602[134] = 0;
   out_7987813158640297602[135] = 0;
   out_7987813158640297602[136] = 0;
   out_7987813158640297602[137] = 0;
   out_7987813158640297602[138] = 0;
   out_7987813158640297602[139] = 0;
   out_7987813158640297602[140] = 0;
   out_7987813158640297602[141] = 0;
   out_7987813158640297602[142] = 0;
   out_7987813158640297602[143] = 0;
   out_7987813158640297602[144] = 0;
   out_7987813158640297602[145] = 0;
   out_7987813158640297602[146] = 0;
   out_7987813158640297602[147] = 0;
   out_7987813158640297602[148] = 0;
   out_7987813158640297602[149] = 0;
   out_7987813158640297602[150] = 0;
   out_7987813158640297602[151] = 0;
   out_7987813158640297602[152] = 1;
   out_7987813158640297602[153] = 0;
   out_7987813158640297602[154] = 0;
   out_7987813158640297602[155] = 0;
   out_7987813158640297602[156] = 0;
   out_7987813158640297602[157] = 0;
   out_7987813158640297602[158] = 0;
   out_7987813158640297602[159] = 0;
   out_7987813158640297602[160] = 0;
   out_7987813158640297602[161] = 0;
   out_7987813158640297602[162] = 0;
   out_7987813158640297602[163] = 0;
   out_7987813158640297602[164] = 0;
   out_7987813158640297602[165] = 0;
   out_7987813158640297602[166] = 0;
   out_7987813158640297602[167] = 0;
   out_7987813158640297602[168] = 0;
   out_7987813158640297602[169] = 0;
   out_7987813158640297602[170] = 0;
   out_7987813158640297602[171] = 1;
   out_7987813158640297602[172] = 0;
   out_7987813158640297602[173] = 0;
   out_7987813158640297602[174] = 0;
   out_7987813158640297602[175] = 0;
   out_7987813158640297602[176] = 0;
   out_7987813158640297602[177] = 0;
   out_7987813158640297602[178] = 0;
   out_7987813158640297602[179] = 0;
   out_7987813158640297602[180] = 0;
   out_7987813158640297602[181] = 0;
   out_7987813158640297602[182] = 0;
   out_7987813158640297602[183] = 0;
   out_7987813158640297602[184] = 0;
   out_7987813158640297602[185] = 0;
   out_7987813158640297602[186] = 0;
   out_7987813158640297602[187] = 0;
   out_7987813158640297602[188] = 0;
   out_7987813158640297602[189] = 0;
   out_7987813158640297602[190] = 1;
   out_7987813158640297602[191] = 0;
   out_7987813158640297602[192] = 0;
   out_7987813158640297602[193] = 0;
   out_7987813158640297602[194] = 0;
   out_7987813158640297602[195] = 0;
   out_7987813158640297602[196] = 0;
   out_7987813158640297602[197] = 0;
   out_7987813158640297602[198] = 0;
   out_7987813158640297602[199] = 0;
   out_7987813158640297602[200] = 0;
   out_7987813158640297602[201] = 0;
   out_7987813158640297602[202] = 0;
   out_7987813158640297602[203] = 0;
   out_7987813158640297602[204] = 0;
   out_7987813158640297602[205] = 0;
   out_7987813158640297602[206] = 0;
   out_7987813158640297602[207] = 0;
   out_7987813158640297602[208] = 0;
   out_7987813158640297602[209] = 1;
   out_7987813158640297602[210] = 0;
   out_7987813158640297602[211] = 0;
   out_7987813158640297602[212] = 0;
   out_7987813158640297602[213] = 0;
   out_7987813158640297602[214] = 0;
   out_7987813158640297602[215] = 0;
   out_7987813158640297602[216] = 0;
   out_7987813158640297602[217] = 0;
   out_7987813158640297602[218] = 0;
   out_7987813158640297602[219] = 0;
   out_7987813158640297602[220] = 0;
   out_7987813158640297602[221] = 0;
   out_7987813158640297602[222] = 0;
   out_7987813158640297602[223] = 0;
   out_7987813158640297602[224] = 0;
   out_7987813158640297602[225] = 0;
   out_7987813158640297602[226] = 0;
   out_7987813158640297602[227] = 0;
   out_7987813158640297602[228] = 1;
   out_7987813158640297602[229] = 0;
   out_7987813158640297602[230] = 0;
   out_7987813158640297602[231] = 0;
   out_7987813158640297602[232] = 0;
   out_7987813158640297602[233] = 0;
   out_7987813158640297602[234] = 0;
   out_7987813158640297602[235] = 0;
   out_7987813158640297602[236] = 0;
   out_7987813158640297602[237] = 0;
   out_7987813158640297602[238] = 0;
   out_7987813158640297602[239] = 0;
   out_7987813158640297602[240] = 0;
   out_7987813158640297602[241] = 0;
   out_7987813158640297602[242] = 0;
   out_7987813158640297602[243] = 0;
   out_7987813158640297602[244] = 0;
   out_7987813158640297602[245] = 0;
   out_7987813158640297602[246] = 0;
   out_7987813158640297602[247] = 1;
   out_7987813158640297602[248] = 0;
   out_7987813158640297602[249] = 0;
   out_7987813158640297602[250] = 0;
   out_7987813158640297602[251] = 0;
   out_7987813158640297602[252] = 0;
   out_7987813158640297602[253] = 0;
   out_7987813158640297602[254] = 0;
   out_7987813158640297602[255] = 0;
   out_7987813158640297602[256] = 0;
   out_7987813158640297602[257] = 0;
   out_7987813158640297602[258] = 0;
   out_7987813158640297602[259] = 0;
   out_7987813158640297602[260] = 0;
   out_7987813158640297602[261] = 0;
   out_7987813158640297602[262] = 0;
   out_7987813158640297602[263] = 0;
   out_7987813158640297602[264] = 0;
   out_7987813158640297602[265] = 0;
   out_7987813158640297602[266] = 1;
   out_7987813158640297602[267] = 0;
   out_7987813158640297602[268] = 0;
   out_7987813158640297602[269] = 0;
   out_7987813158640297602[270] = 0;
   out_7987813158640297602[271] = 0;
   out_7987813158640297602[272] = 0;
   out_7987813158640297602[273] = 0;
   out_7987813158640297602[274] = 0;
   out_7987813158640297602[275] = 0;
   out_7987813158640297602[276] = 0;
   out_7987813158640297602[277] = 0;
   out_7987813158640297602[278] = 0;
   out_7987813158640297602[279] = 0;
   out_7987813158640297602[280] = 0;
   out_7987813158640297602[281] = 0;
   out_7987813158640297602[282] = 0;
   out_7987813158640297602[283] = 0;
   out_7987813158640297602[284] = 0;
   out_7987813158640297602[285] = 1;
   out_7987813158640297602[286] = 0;
   out_7987813158640297602[287] = 0;
   out_7987813158640297602[288] = 0;
   out_7987813158640297602[289] = 0;
   out_7987813158640297602[290] = 0;
   out_7987813158640297602[291] = 0;
   out_7987813158640297602[292] = 0;
   out_7987813158640297602[293] = 0;
   out_7987813158640297602[294] = 0;
   out_7987813158640297602[295] = 0;
   out_7987813158640297602[296] = 0;
   out_7987813158640297602[297] = 0;
   out_7987813158640297602[298] = 0;
   out_7987813158640297602[299] = 0;
   out_7987813158640297602[300] = 0;
   out_7987813158640297602[301] = 0;
   out_7987813158640297602[302] = 0;
   out_7987813158640297602[303] = 0;
   out_7987813158640297602[304] = 1;
   out_7987813158640297602[305] = 0;
   out_7987813158640297602[306] = 0;
   out_7987813158640297602[307] = 0;
   out_7987813158640297602[308] = 0;
   out_7987813158640297602[309] = 0;
   out_7987813158640297602[310] = 0;
   out_7987813158640297602[311] = 0;
   out_7987813158640297602[312] = 0;
   out_7987813158640297602[313] = 0;
   out_7987813158640297602[314] = 0;
   out_7987813158640297602[315] = 0;
   out_7987813158640297602[316] = 0;
   out_7987813158640297602[317] = 0;
   out_7987813158640297602[318] = 0;
   out_7987813158640297602[319] = 0;
   out_7987813158640297602[320] = 0;
   out_7987813158640297602[321] = 0;
   out_7987813158640297602[322] = 0;
   out_7987813158640297602[323] = 1;
}
void h_4(double *state, double *unused, double *out_6403283276434054548) {
   out_6403283276434054548[0] = state[6] + state[9];
   out_6403283276434054548[1] = state[7] + state[10];
   out_6403283276434054548[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2177963856913310384) {
   out_2177963856913310384[0] = 0;
   out_2177963856913310384[1] = 0;
   out_2177963856913310384[2] = 0;
   out_2177963856913310384[3] = 0;
   out_2177963856913310384[4] = 0;
   out_2177963856913310384[5] = 0;
   out_2177963856913310384[6] = 1;
   out_2177963856913310384[7] = 0;
   out_2177963856913310384[8] = 0;
   out_2177963856913310384[9] = 1;
   out_2177963856913310384[10] = 0;
   out_2177963856913310384[11] = 0;
   out_2177963856913310384[12] = 0;
   out_2177963856913310384[13] = 0;
   out_2177963856913310384[14] = 0;
   out_2177963856913310384[15] = 0;
   out_2177963856913310384[16] = 0;
   out_2177963856913310384[17] = 0;
   out_2177963856913310384[18] = 0;
   out_2177963856913310384[19] = 0;
   out_2177963856913310384[20] = 0;
   out_2177963856913310384[21] = 0;
   out_2177963856913310384[22] = 0;
   out_2177963856913310384[23] = 0;
   out_2177963856913310384[24] = 0;
   out_2177963856913310384[25] = 1;
   out_2177963856913310384[26] = 0;
   out_2177963856913310384[27] = 0;
   out_2177963856913310384[28] = 1;
   out_2177963856913310384[29] = 0;
   out_2177963856913310384[30] = 0;
   out_2177963856913310384[31] = 0;
   out_2177963856913310384[32] = 0;
   out_2177963856913310384[33] = 0;
   out_2177963856913310384[34] = 0;
   out_2177963856913310384[35] = 0;
   out_2177963856913310384[36] = 0;
   out_2177963856913310384[37] = 0;
   out_2177963856913310384[38] = 0;
   out_2177963856913310384[39] = 0;
   out_2177963856913310384[40] = 0;
   out_2177963856913310384[41] = 0;
   out_2177963856913310384[42] = 0;
   out_2177963856913310384[43] = 0;
   out_2177963856913310384[44] = 1;
   out_2177963856913310384[45] = 0;
   out_2177963856913310384[46] = 0;
   out_2177963856913310384[47] = 1;
   out_2177963856913310384[48] = 0;
   out_2177963856913310384[49] = 0;
   out_2177963856913310384[50] = 0;
   out_2177963856913310384[51] = 0;
   out_2177963856913310384[52] = 0;
   out_2177963856913310384[53] = 0;
}
void h_10(double *state, double *unused, double *out_1393547450671943209) {
   out_1393547450671943209[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1393547450671943209[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1393547450671943209[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_5710717406554958455) {
   out_5710717406554958455[0] = 0;
   out_5710717406554958455[1] = 9.8100000000000005*cos(state[1]);
   out_5710717406554958455[2] = 0;
   out_5710717406554958455[3] = 0;
   out_5710717406554958455[4] = -state[8];
   out_5710717406554958455[5] = state[7];
   out_5710717406554958455[6] = 0;
   out_5710717406554958455[7] = state[5];
   out_5710717406554958455[8] = -state[4];
   out_5710717406554958455[9] = 0;
   out_5710717406554958455[10] = 0;
   out_5710717406554958455[11] = 0;
   out_5710717406554958455[12] = 1;
   out_5710717406554958455[13] = 0;
   out_5710717406554958455[14] = 0;
   out_5710717406554958455[15] = 1;
   out_5710717406554958455[16] = 0;
   out_5710717406554958455[17] = 0;
   out_5710717406554958455[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_5710717406554958455[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_5710717406554958455[20] = 0;
   out_5710717406554958455[21] = state[8];
   out_5710717406554958455[22] = 0;
   out_5710717406554958455[23] = -state[6];
   out_5710717406554958455[24] = -state[5];
   out_5710717406554958455[25] = 0;
   out_5710717406554958455[26] = state[3];
   out_5710717406554958455[27] = 0;
   out_5710717406554958455[28] = 0;
   out_5710717406554958455[29] = 0;
   out_5710717406554958455[30] = 0;
   out_5710717406554958455[31] = 1;
   out_5710717406554958455[32] = 0;
   out_5710717406554958455[33] = 0;
   out_5710717406554958455[34] = 1;
   out_5710717406554958455[35] = 0;
   out_5710717406554958455[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_5710717406554958455[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_5710717406554958455[38] = 0;
   out_5710717406554958455[39] = -state[7];
   out_5710717406554958455[40] = state[6];
   out_5710717406554958455[41] = 0;
   out_5710717406554958455[42] = state[4];
   out_5710717406554958455[43] = -state[3];
   out_5710717406554958455[44] = 0;
   out_5710717406554958455[45] = 0;
   out_5710717406554958455[46] = 0;
   out_5710717406554958455[47] = 0;
   out_5710717406554958455[48] = 0;
   out_5710717406554958455[49] = 0;
   out_5710717406554958455[50] = 1;
   out_5710717406554958455[51] = 0;
   out_5710717406554958455[52] = 0;
   out_5710717406554958455[53] = 1;
}
void h_13(double *state, double *unused, double *out_7617010905681377377) {
   out_7617010905681377377[0] = state[3];
   out_7617010905681377377[1] = state[4];
   out_7617010905681377377[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5390237682245643185) {
   out_5390237682245643185[0] = 0;
   out_5390237682245643185[1] = 0;
   out_5390237682245643185[2] = 0;
   out_5390237682245643185[3] = 1;
   out_5390237682245643185[4] = 0;
   out_5390237682245643185[5] = 0;
   out_5390237682245643185[6] = 0;
   out_5390237682245643185[7] = 0;
   out_5390237682245643185[8] = 0;
   out_5390237682245643185[9] = 0;
   out_5390237682245643185[10] = 0;
   out_5390237682245643185[11] = 0;
   out_5390237682245643185[12] = 0;
   out_5390237682245643185[13] = 0;
   out_5390237682245643185[14] = 0;
   out_5390237682245643185[15] = 0;
   out_5390237682245643185[16] = 0;
   out_5390237682245643185[17] = 0;
   out_5390237682245643185[18] = 0;
   out_5390237682245643185[19] = 0;
   out_5390237682245643185[20] = 0;
   out_5390237682245643185[21] = 0;
   out_5390237682245643185[22] = 1;
   out_5390237682245643185[23] = 0;
   out_5390237682245643185[24] = 0;
   out_5390237682245643185[25] = 0;
   out_5390237682245643185[26] = 0;
   out_5390237682245643185[27] = 0;
   out_5390237682245643185[28] = 0;
   out_5390237682245643185[29] = 0;
   out_5390237682245643185[30] = 0;
   out_5390237682245643185[31] = 0;
   out_5390237682245643185[32] = 0;
   out_5390237682245643185[33] = 0;
   out_5390237682245643185[34] = 0;
   out_5390237682245643185[35] = 0;
   out_5390237682245643185[36] = 0;
   out_5390237682245643185[37] = 0;
   out_5390237682245643185[38] = 0;
   out_5390237682245643185[39] = 0;
   out_5390237682245643185[40] = 0;
   out_5390237682245643185[41] = 1;
   out_5390237682245643185[42] = 0;
   out_5390237682245643185[43] = 0;
   out_5390237682245643185[44] = 0;
   out_5390237682245643185[45] = 0;
   out_5390237682245643185[46] = 0;
   out_5390237682245643185[47] = 0;
   out_5390237682245643185[48] = 0;
   out_5390237682245643185[49] = 0;
   out_5390237682245643185[50] = 0;
   out_5390237682245643185[51] = 0;
   out_5390237682245643185[52] = 0;
   out_5390237682245643185[53] = 0;
}
void h_14(double *state, double *unused, double *out_8531549550667708130) {
   out_8531549550667708130[0] = state[6];
   out_8531549550667708130[1] = state[7];
   out_8531549550667708130[2] = state[8];
}
void H_14(double *state, double *unused, double *out_904824575382061912) {
   out_904824575382061912[0] = 0;
   out_904824575382061912[1] = 0;
   out_904824575382061912[2] = 0;
   out_904824575382061912[3] = 0;
   out_904824575382061912[4] = 0;
   out_904824575382061912[5] = 0;
   out_904824575382061912[6] = 1;
   out_904824575382061912[7] = 0;
   out_904824575382061912[8] = 0;
   out_904824575382061912[9] = 0;
   out_904824575382061912[10] = 0;
   out_904824575382061912[11] = 0;
   out_904824575382061912[12] = 0;
   out_904824575382061912[13] = 0;
   out_904824575382061912[14] = 0;
   out_904824575382061912[15] = 0;
   out_904824575382061912[16] = 0;
   out_904824575382061912[17] = 0;
   out_904824575382061912[18] = 0;
   out_904824575382061912[19] = 0;
   out_904824575382061912[20] = 0;
   out_904824575382061912[21] = 0;
   out_904824575382061912[22] = 0;
   out_904824575382061912[23] = 0;
   out_904824575382061912[24] = 0;
   out_904824575382061912[25] = 1;
   out_904824575382061912[26] = 0;
   out_904824575382061912[27] = 0;
   out_904824575382061912[28] = 0;
   out_904824575382061912[29] = 0;
   out_904824575382061912[30] = 0;
   out_904824575382061912[31] = 0;
   out_904824575382061912[32] = 0;
   out_904824575382061912[33] = 0;
   out_904824575382061912[34] = 0;
   out_904824575382061912[35] = 0;
   out_904824575382061912[36] = 0;
   out_904824575382061912[37] = 0;
   out_904824575382061912[38] = 0;
   out_904824575382061912[39] = 0;
   out_904824575382061912[40] = 0;
   out_904824575382061912[41] = 0;
   out_904824575382061912[42] = 0;
   out_904824575382061912[43] = 0;
   out_904824575382061912[44] = 1;
   out_904824575382061912[45] = 0;
   out_904824575382061912[46] = 0;
   out_904824575382061912[47] = 0;
   out_904824575382061912[48] = 0;
   out_904824575382061912[49] = 0;
   out_904824575382061912[50] = 0;
   out_904824575382061912[51] = 0;
   out_904824575382061912[52] = 0;
   out_904824575382061912[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_8471790710828161548) {
  err_fun(nom_x, delta_x, out_8471790710828161548);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7250334496104829026) {
  inv_err_fun(nom_x, true_x, out_7250334496104829026);
}
void pose_H_mod_fun(double *state, double *out_7324418550738419890) {
  H_mod_fun(state, out_7324418550738419890);
}
void pose_f_fun(double *state, double dt, double *out_659431435586813424) {
  f_fun(state,  dt, out_659431435586813424);
}
void pose_F_fun(double *state, double dt, double *out_7987813158640297602) {
  F_fun(state,  dt, out_7987813158640297602);
}
void pose_h_4(double *state, double *unused, double *out_6403283276434054548) {
  h_4(state, unused, out_6403283276434054548);
}
void pose_H_4(double *state, double *unused, double *out_2177963856913310384) {
  H_4(state, unused, out_2177963856913310384);
}
void pose_h_10(double *state, double *unused, double *out_1393547450671943209) {
  h_10(state, unused, out_1393547450671943209);
}
void pose_H_10(double *state, double *unused, double *out_5710717406554958455) {
  H_10(state, unused, out_5710717406554958455);
}
void pose_h_13(double *state, double *unused, double *out_7617010905681377377) {
  h_13(state, unused, out_7617010905681377377);
}
void pose_H_13(double *state, double *unused, double *out_5390237682245643185) {
  H_13(state, unused, out_5390237682245643185);
}
void pose_h_14(double *state, double *unused, double *out_8531549550667708130) {
  h_14(state, unused, out_8531549550667708130);
}
void pose_H_14(double *state, double *unused, double *out_904824575382061912) {
  H_14(state, unused, out_904824575382061912);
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
