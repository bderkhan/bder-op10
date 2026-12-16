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
void err_fun(double *nom_x, double *delta_x, double *out_6479387920473982767) {
   out_6479387920473982767[0] = delta_x[0] + nom_x[0];
   out_6479387920473982767[1] = delta_x[1] + nom_x[1];
   out_6479387920473982767[2] = delta_x[2] + nom_x[2];
   out_6479387920473982767[3] = delta_x[3] + nom_x[3];
   out_6479387920473982767[4] = delta_x[4] + nom_x[4];
   out_6479387920473982767[5] = delta_x[5] + nom_x[5];
   out_6479387920473982767[6] = delta_x[6] + nom_x[6];
   out_6479387920473982767[7] = delta_x[7] + nom_x[7];
   out_6479387920473982767[8] = delta_x[8] + nom_x[8];
   out_6479387920473982767[9] = delta_x[9] + nom_x[9];
   out_6479387920473982767[10] = delta_x[10] + nom_x[10];
   out_6479387920473982767[11] = delta_x[11] + nom_x[11];
   out_6479387920473982767[12] = delta_x[12] + nom_x[12];
   out_6479387920473982767[13] = delta_x[13] + nom_x[13];
   out_6479387920473982767[14] = delta_x[14] + nom_x[14];
   out_6479387920473982767[15] = delta_x[15] + nom_x[15];
   out_6479387920473982767[16] = delta_x[16] + nom_x[16];
   out_6479387920473982767[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7584786125141071754) {
   out_7584786125141071754[0] = -nom_x[0] + true_x[0];
   out_7584786125141071754[1] = -nom_x[1] + true_x[1];
   out_7584786125141071754[2] = -nom_x[2] + true_x[2];
   out_7584786125141071754[3] = -nom_x[3] + true_x[3];
   out_7584786125141071754[4] = -nom_x[4] + true_x[4];
   out_7584786125141071754[5] = -nom_x[5] + true_x[5];
   out_7584786125141071754[6] = -nom_x[6] + true_x[6];
   out_7584786125141071754[7] = -nom_x[7] + true_x[7];
   out_7584786125141071754[8] = -nom_x[8] + true_x[8];
   out_7584786125141071754[9] = -nom_x[9] + true_x[9];
   out_7584786125141071754[10] = -nom_x[10] + true_x[10];
   out_7584786125141071754[11] = -nom_x[11] + true_x[11];
   out_7584786125141071754[12] = -nom_x[12] + true_x[12];
   out_7584786125141071754[13] = -nom_x[13] + true_x[13];
   out_7584786125141071754[14] = -nom_x[14] + true_x[14];
   out_7584786125141071754[15] = -nom_x[15] + true_x[15];
   out_7584786125141071754[16] = -nom_x[16] + true_x[16];
   out_7584786125141071754[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5916108479663083364) {
   out_5916108479663083364[0] = 1.0;
   out_5916108479663083364[1] = 0.0;
   out_5916108479663083364[2] = 0.0;
   out_5916108479663083364[3] = 0.0;
   out_5916108479663083364[4] = 0.0;
   out_5916108479663083364[5] = 0.0;
   out_5916108479663083364[6] = 0.0;
   out_5916108479663083364[7] = 0.0;
   out_5916108479663083364[8] = 0.0;
   out_5916108479663083364[9] = 0.0;
   out_5916108479663083364[10] = 0.0;
   out_5916108479663083364[11] = 0.0;
   out_5916108479663083364[12] = 0.0;
   out_5916108479663083364[13] = 0.0;
   out_5916108479663083364[14] = 0.0;
   out_5916108479663083364[15] = 0.0;
   out_5916108479663083364[16] = 0.0;
   out_5916108479663083364[17] = 0.0;
   out_5916108479663083364[18] = 0.0;
   out_5916108479663083364[19] = 1.0;
   out_5916108479663083364[20] = 0.0;
   out_5916108479663083364[21] = 0.0;
   out_5916108479663083364[22] = 0.0;
   out_5916108479663083364[23] = 0.0;
   out_5916108479663083364[24] = 0.0;
   out_5916108479663083364[25] = 0.0;
   out_5916108479663083364[26] = 0.0;
   out_5916108479663083364[27] = 0.0;
   out_5916108479663083364[28] = 0.0;
   out_5916108479663083364[29] = 0.0;
   out_5916108479663083364[30] = 0.0;
   out_5916108479663083364[31] = 0.0;
   out_5916108479663083364[32] = 0.0;
   out_5916108479663083364[33] = 0.0;
   out_5916108479663083364[34] = 0.0;
   out_5916108479663083364[35] = 0.0;
   out_5916108479663083364[36] = 0.0;
   out_5916108479663083364[37] = 0.0;
   out_5916108479663083364[38] = 1.0;
   out_5916108479663083364[39] = 0.0;
   out_5916108479663083364[40] = 0.0;
   out_5916108479663083364[41] = 0.0;
   out_5916108479663083364[42] = 0.0;
   out_5916108479663083364[43] = 0.0;
   out_5916108479663083364[44] = 0.0;
   out_5916108479663083364[45] = 0.0;
   out_5916108479663083364[46] = 0.0;
   out_5916108479663083364[47] = 0.0;
   out_5916108479663083364[48] = 0.0;
   out_5916108479663083364[49] = 0.0;
   out_5916108479663083364[50] = 0.0;
   out_5916108479663083364[51] = 0.0;
   out_5916108479663083364[52] = 0.0;
   out_5916108479663083364[53] = 0.0;
   out_5916108479663083364[54] = 0.0;
   out_5916108479663083364[55] = 0.0;
   out_5916108479663083364[56] = 0.0;
   out_5916108479663083364[57] = 1.0;
   out_5916108479663083364[58] = 0.0;
   out_5916108479663083364[59] = 0.0;
   out_5916108479663083364[60] = 0.0;
   out_5916108479663083364[61] = 0.0;
   out_5916108479663083364[62] = 0.0;
   out_5916108479663083364[63] = 0.0;
   out_5916108479663083364[64] = 0.0;
   out_5916108479663083364[65] = 0.0;
   out_5916108479663083364[66] = 0.0;
   out_5916108479663083364[67] = 0.0;
   out_5916108479663083364[68] = 0.0;
   out_5916108479663083364[69] = 0.0;
   out_5916108479663083364[70] = 0.0;
   out_5916108479663083364[71] = 0.0;
   out_5916108479663083364[72] = 0.0;
   out_5916108479663083364[73] = 0.0;
   out_5916108479663083364[74] = 0.0;
   out_5916108479663083364[75] = 0.0;
   out_5916108479663083364[76] = 1.0;
   out_5916108479663083364[77] = 0.0;
   out_5916108479663083364[78] = 0.0;
   out_5916108479663083364[79] = 0.0;
   out_5916108479663083364[80] = 0.0;
   out_5916108479663083364[81] = 0.0;
   out_5916108479663083364[82] = 0.0;
   out_5916108479663083364[83] = 0.0;
   out_5916108479663083364[84] = 0.0;
   out_5916108479663083364[85] = 0.0;
   out_5916108479663083364[86] = 0.0;
   out_5916108479663083364[87] = 0.0;
   out_5916108479663083364[88] = 0.0;
   out_5916108479663083364[89] = 0.0;
   out_5916108479663083364[90] = 0.0;
   out_5916108479663083364[91] = 0.0;
   out_5916108479663083364[92] = 0.0;
   out_5916108479663083364[93] = 0.0;
   out_5916108479663083364[94] = 0.0;
   out_5916108479663083364[95] = 1.0;
   out_5916108479663083364[96] = 0.0;
   out_5916108479663083364[97] = 0.0;
   out_5916108479663083364[98] = 0.0;
   out_5916108479663083364[99] = 0.0;
   out_5916108479663083364[100] = 0.0;
   out_5916108479663083364[101] = 0.0;
   out_5916108479663083364[102] = 0.0;
   out_5916108479663083364[103] = 0.0;
   out_5916108479663083364[104] = 0.0;
   out_5916108479663083364[105] = 0.0;
   out_5916108479663083364[106] = 0.0;
   out_5916108479663083364[107] = 0.0;
   out_5916108479663083364[108] = 0.0;
   out_5916108479663083364[109] = 0.0;
   out_5916108479663083364[110] = 0.0;
   out_5916108479663083364[111] = 0.0;
   out_5916108479663083364[112] = 0.0;
   out_5916108479663083364[113] = 0.0;
   out_5916108479663083364[114] = 1.0;
   out_5916108479663083364[115] = 0.0;
   out_5916108479663083364[116] = 0.0;
   out_5916108479663083364[117] = 0.0;
   out_5916108479663083364[118] = 0.0;
   out_5916108479663083364[119] = 0.0;
   out_5916108479663083364[120] = 0.0;
   out_5916108479663083364[121] = 0.0;
   out_5916108479663083364[122] = 0.0;
   out_5916108479663083364[123] = 0.0;
   out_5916108479663083364[124] = 0.0;
   out_5916108479663083364[125] = 0.0;
   out_5916108479663083364[126] = 0.0;
   out_5916108479663083364[127] = 0.0;
   out_5916108479663083364[128] = 0.0;
   out_5916108479663083364[129] = 0.0;
   out_5916108479663083364[130] = 0.0;
   out_5916108479663083364[131] = 0.0;
   out_5916108479663083364[132] = 0.0;
   out_5916108479663083364[133] = 1.0;
   out_5916108479663083364[134] = 0.0;
   out_5916108479663083364[135] = 0.0;
   out_5916108479663083364[136] = 0.0;
   out_5916108479663083364[137] = 0.0;
   out_5916108479663083364[138] = 0.0;
   out_5916108479663083364[139] = 0.0;
   out_5916108479663083364[140] = 0.0;
   out_5916108479663083364[141] = 0.0;
   out_5916108479663083364[142] = 0.0;
   out_5916108479663083364[143] = 0.0;
   out_5916108479663083364[144] = 0.0;
   out_5916108479663083364[145] = 0.0;
   out_5916108479663083364[146] = 0.0;
   out_5916108479663083364[147] = 0.0;
   out_5916108479663083364[148] = 0.0;
   out_5916108479663083364[149] = 0.0;
   out_5916108479663083364[150] = 0.0;
   out_5916108479663083364[151] = 0.0;
   out_5916108479663083364[152] = 1.0;
   out_5916108479663083364[153] = 0.0;
   out_5916108479663083364[154] = 0.0;
   out_5916108479663083364[155] = 0.0;
   out_5916108479663083364[156] = 0.0;
   out_5916108479663083364[157] = 0.0;
   out_5916108479663083364[158] = 0.0;
   out_5916108479663083364[159] = 0.0;
   out_5916108479663083364[160] = 0.0;
   out_5916108479663083364[161] = 0.0;
   out_5916108479663083364[162] = 0.0;
   out_5916108479663083364[163] = 0.0;
   out_5916108479663083364[164] = 0.0;
   out_5916108479663083364[165] = 0.0;
   out_5916108479663083364[166] = 0.0;
   out_5916108479663083364[167] = 0.0;
   out_5916108479663083364[168] = 0.0;
   out_5916108479663083364[169] = 0.0;
   out_5916108479663083364[170] = 0.0;
   out_5916108479663083364[171] = 1.0;
   out_5916108479663083364[172] = 0.0;
   out_5916108479663083364[173] = 0.0;
   out_5916108479663083364[174] = 0.0;
   out_5916108479663083364[175] = 0.0;
   out_5916108479663083364[176] = 0.0;
   out_5916108479663083364[177] = 0.0;
   out_5916108479663083364[178] = 0.0;
   out_5916108479663083364[179] = 0.0;
   out_5916108479663083364[180] = 0.0;
   out_5916108479663083364[181] = 0.0;
   out_5916108479663083364[182] = 0.0;
   out_5916108479663083364[183] = 0.0;
   out_5916108479663083364[184] = 0.0;
   out_5916108479663083364[185] = 0.0;
   out_5916108479663083364[186] = 0.0;
   out_5916108479663083364[187] = 0.0;
   out_5916108479663083364[188] = 0.0;
   out_5916108479663083364[189] = 0.0;
   out_5916108479663083364[190] = 1.0;
   out_5916108479663083364[191] = 0.0;
   out_5916108479663083364[192] = 0.0;
   out_5916108479663083364[193] = 0.0;
   out_5916108479663083364[194] = 0.0;
   out_5916108479663083364[195] = 0.0;
   out_5916108479663083364[196] = 0.0;
   out_5916108479663083364[197] = 0.0;
   out_5916108479663083364[198] = 0.0;
   out_5916108479663083364[199] = 0.0;
   out_5916108479663083364[200] = 0.0;
   out_5916108479663083364[201] = 0.0;
   out_5916108479663083364[202] = 0.0;
   out_5916108479663083364[203] = 0.0;
   out_5916108479663083364[204] = 0.0;
   out_5916108479663083364[205] = 0.0;
   out_5916108479663083364[206] = 0.0;
   out_5916108479663083364[207] = 0.0;
   out_5916108479663083364[208] = 0.0;
   out_5916108479663083364[209] = 1.0;
   out_5916108479663083364[210] = 0.0;
   out_5916108479663083364[211] = 0.0;
   out_5916108479663083364[212] = 0.0;
   out_5916108479663083364[213] = 0.0;
   out_5916108479663083364[214] = 0.0;
   out_5916108479663083364[215] = 0.0;
   out_5916108479663083364[216] = 0.0;
   out_5916108479663083364[217] = 0.0;
   out_5916108479663083364[218] = 0.0;
   out_5916108479663083364[219] = 0.0;
   out_5916108479663083364[220] = 0.0;
   out_5916108479663083364[221] = 0.0;
   out_5916108479663083364[222] = 0.0;
   out_5916108479663083364[223] = 0.0;
   out_5916108479663083364[224] = 0.0;
   out_5916108479663083364[225] = 0.0;
   out_5916108479663083364[226] = 0.0;
   out_5916108479663083364[227] = 0.0;
   out_5916108479663083364[228] = 1.0;
   out_5916108479663083364[229] = 0.0;
   out_5916108479663083364[230] = 0.0;
   out_5916108479663083364[231] = 0.0;
   out_5916108479663083364[232] = 0.0;
   out_5916108479663083364[233] = 0.0;
   out_5916108479663083364[234] = 0.0;
   out_5916108479663083364[235] = 0.0;
   out_5916108479663083364[236] = 0.0;
   out_5916108479663083364[237] = 0.0;
   out_5916108479663083364[238] = 0.0;
   out_5916108479663083364[239] = 0.0;
   out_5916108479663083364[240] = 0.0;
   out_5916108479663083364[241] = 0.0;
   out_5916108479663083364[242] = 0.0;
   out_5916108479663083364[243] = 0.0;
   out_5916108479663083364[244] = 0.0;
   out_5916108479663083364[245] = 0.0;
   out_5916108479663083364[246] = 0.0;
   out_5916108479663083364[247] = 1.0;
   out_5916108479663083364[248] = 0.0;
   out_5916108479663083364[249] = 0.0;
   out_5916108479663083364[250] = 0.0;
   out_5916108479663083364[251] = 0.0;
   out_5916108479663083364[252] = 0.0;
   out_5916108479663083364[253] = 0.0;
   out_5916108479663083364[254] = 0.0;
   out_5916108479663083364[255] = 0.0;
   out_5916108479663083364[256] = 0.0;
   out_5916108479663083364[257] = 0.0;
   out_5916108479663083364[258] = 0.0;
   out_5916108479663083364[259] = 0.0;
   out_5916108479663083364[260] = 0.0;
   out_5916108479663083364[261] = 0.0;
   out_5916108479663083364[262] = 0.0;
   out_5916108479663083364[263] = 0.0;
   out_5916108479663083364[264] = 0.0;
   out_5916108479663083364[265] = 0.0;
   out_5916108479663083364[266] = 1.0;
   out_5916108479663083364[267] = 0.0;
   out_5916108479663083364[268] = 0.0;
   out_5916108479663083364[269] = 0.0;
   out_5916108479663083364[270] = 0.0;
   out_5916108479663083364[271] = 0.0;
   out_5916108479663083364[272] = 0.0;
   out_5916108479663083364[273] = 0.0;
   out_5916108479663083364[274] = 0.0;
   out_5916108479663083364[275] = 0.0;
   out_5916108479663083364[276] = 0.0;
   out_5916108479663083364[277] = 0.0;
   out_5916108479663083364[278] = 0.0;
   out_5916108479663083364[279] = 0.0;
   out_5916108479663083364[280] = 0.0;
   out_5916108479663083364[281] = 0.0;
   out_5916108479663083364[282] = 0.0;
   out_5916108479663083364[283] = 0.0;
   out_5916108479663083364[284] = 0.0;
   out_5916108479663083364[285] = 1.0;
   out_5916108479663083364[286] = 0.0;
   out_5916108479663083364[287] = 0.0;
   out_5916108479663083364[288] = 0.0;
   out_5916108479663083364[289] = 0.0;
   out_5916108479663083364[290] = 0.0;
   out_5916108479663083364[291] = 0.0;
   out_5916108479663083364[292] = 0.0;
   out_5916108479663083364[293] = 0.0;
   out_5916108479663083364[294] = 0.0;
   out_5916108479663083364[295] = 0.0;
   out_5916108479663083364[296] = 0.0;
   out_5916108479663083364[297] = 0.0;
   out_5916108479663083364[298] = 0.0;
   out_5916108479663083364[299] = 0.0;
   out_5916108479663083364[300] = 0.0;
   out_5916108479663083364[301] = 0.0;
   out_5916108479663083364[302] = 0.0;
   out_5916108479663083364[303] = 0.0;
   out_5916108479663083364[304] = 1.0;
   out_5916108479663083364[305] = 0.0;
   out_5916108479663083364[306] = 0.0;
   out_5916108479663083364[307] = 0.0;
   out_5916108479663083364[308] = 0.0;
   out_5916108479663083364[309] = 0.0;
   out_5916108479663083364[310] = 0.0;
   out_5916108479663083364[311] = 0.0;
   out_5916108479663083364[312] = 0.0;
   out_5916108479663083364[313] = 0.0;
   out_5916108479663083364[314] = 0.0;
   out_5916108479663083364[315] = 0.0;
   out_5916108479663083364[316] = 0.0;
   out_5916108479663083364[317] = 0.0;
   out_5916108479663083364[318] = 0.0;
   out_5916108479663083364[319] = 0.0;
   out_5916108479663083364[320] = 0.0;
   out_5916108479663083364[321] = 0.0;
   out_5916108479663083364[322] = 0.0;
   out_5916108479663083364[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_2670719572429826671) {
   out_2670719572429826671[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_2670719572429826671[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_2670719572429826671[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_2670719572429826671[3] = dt*state[12] + state[3];
   out_2670719572429826671[4] = dt*state[13] + state[4];
   out_2670719572429826671[5] = dt*state[14] + state[5];
   out_2670719572429826671[6] = state[6];
   out_2670719572429826671[7] = state[7];
   out_2670719572429826671[8] = state[8];
   out_2670719572429826671[9] = state[9];
   out_2670719572429826671[10] = state[10];
   out_2670719572429826671[11] = state[11];
   out_2670719572429826671[12] = state[12];
   out_2670719572429826671[13] = state[13];
   out_2670719572429826671[14] = state[14];
   out_2670719572429826671[15] = state[15];
   out_2670719572429826671[16] = state[16];
   out_2670719572429826671[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7039546338496109917) {
   out_7039546338496109917[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7039546338496109917[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7039546338496109917[2] = 0;
   out_7039546338496109917[3] = 0;
   out_7039546338496109917[4] = 0;
   out_7039546338496109917[5] = 0;
   out_7039546338496109917[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7039546338496109917[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7039546338496109917[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7039546338496109917[9] = 0;
   out_7039546338496109917[10] = 0;
   out_7039546338496109917[11] = 0;
   out_7039546338496109917[12] = 0;
   out_7039546338496109917[13] = 0;
   out_7039546338496109917[14] = 0;
   out_7039546338496109917[15] = 0;
   out_7039546338496109917[16] = 0;
   out_7039546338496109917[17] = 0;
   out_7039546338496109917[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7039546338496109917[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7039546338496109917[20] = 0;
   out_7039546338496109917[21] = 0;
   out_7039546338496109917[22] = 0;
   out_7039546338496109917[23] = 0;
   out_7039546338496109917[24] = 0;
   out_7039546338496109917[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7039546338496109917[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7039546338496109917[27] = 0;
   out_7039546338496109917[28] = 0;
   out_7039546338496109917[29] = 0;
   out_7039546338496109917[30] = 0;
   out_7039546338496109917[31] = 0;
   out_7039546338496109917[32] = 0;
   out_7039546338496109917[33] = 0;
   out_7039546338496109917[34] = 0;
   out_7039546338496109917[35] = 0;
   out_7039546338496109917[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7039546338496109917[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7039546338496109917[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7039546338496109917[39] = 0;
   out_7039546338496109917[40] = 0;
   out_7039546338496109917[41] = 0;
   out_7039546338496109917[42] = 0;
   out_7039546338496109917[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7039546338496109917[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7039546338496109917[45] = 0;
   out_7039546338496109917[46] = 0;
   out_7039546338496109917[47] = 0;
   out_7039546338496109917[48] = 0;
   out_7039546338496109917[49] = 0;
   out_7039546338496109917[50] = 0;
   out_7039546338496109917[51] = 0;
   out_7039546338496109917[52] = 0;
   out_7039546338496109917[53] = 0;
   out_7039546338496109917[54] = 0;
   out_7039546338496109917[55] = 0;
   out_7039546338496109917[56] = 0;
   out_7039546338496109917[57] = 1;
   out_7039546338496109917[58] = 0;
   out_7039546338496109917[59] = 0;
   out_7039546338496109917[60] = 0;
   out_7039546338496109917[61] = 0;
   out_7039546338496109917[62] = 0;
   out_7039546338496109917[63] = 0;
   out_7039546338496109917[64] = 0;
   out_7039546338496109917[65] = 0;
   out_7039546338496109917[66] = dt;
   out_7039546338496109917[67] = 0;
   out_7039546338496109917[68] = 0;
   out_7039546338496109917[69] = 0;
   out_7039546338496109917[70] = 0;
   out_7039546338496109917[71] = 0;
   out_7039546338496109917[72] = 0;
   out_7039546338496109917[73] = 0;
   out_7039546338496109917[74] = 0;
   out_7039546338496109917[75] = 0;
   out_7039546338496109917[76] = 1;
   out_7039546338496109917[77] = 0;
   out_7039546338496109917[78] = 0;
   out_7039546338496109917[79] = 0;
   out_7039546338496109917[80] = 0;
   out_7039546338496109917[81] = 0;
   out_7039546338496109917[82] = 0;
   out_7039546338496109917[83] = 0;
   out_7039546338496109917[84] = 0;
   out_7039546338496109917[85] = dt;
   out_7039546338496109917[86] = 0;
   out_7039546338496109917[87] = 0;
   out_7039546338496109917[88] = 0;
   out_7039546338496109917[89] = 0;
   out_7039546338496109917[90] = 0;
   out_7039546338496109917[91] = 0;
   out_7039546338496109917[92] = 0;
   out_7039546338496109917[93] = 0;
   out_7039546338496109917[94] = 0;
   out_7039546338496109917[95] = 1;
   out_7039546338496109917[96] = 0;
   out_7039546338496109917[97] = 0;
   out_7039546338496109917[98] = 0;
   out_7039546338496109917[99] = 0;
   out_7039546338496109917[100] = 0;
   out_7039546338496109917[101] = 0;
   out_7039546338496109917[102] = 0;
   out_7039546338496109917[103] = 0;
   out_7039546338496109917[104] = dt;
   out_7039546338496109917[105] = 0;
   out_7039546338496109917[106] = 0;
   out_7039546338496109917[107] = 0;
   out_7039546338496109917[108] = 0;
   out_7039546338496109917[109] = 0;
   out_7039546338496109917[110] = 0;
   out_7039546338496109917[111] = 0;
   out_7039546338496109917[112] = 0;
   out_7039546338496109917[113] = 0;
   out_7039546338496109917[114] = 1;
   out_7039546338496109917[115] = 0;
   out_7039546338496109917[116] = 0;
   out_7039546338496109917[117] = 0;
   out_7039546338496109917[118] = 0;
   out_7039546338496109917[119] = 0;
   out_7039546338496109917[120] = 0;
   out_7039546338496109917[121] = 0;
   out_7039546338496109917[122] = 0;
   out_7039546338496109917[123] = 0;
   out_7039546338496109917[124] = 0;
   out_7039546338496109917[125] = 0;
   out_7039546338496109917[126] = 0;
   out_7039546338496109917[127] = 0;
   out_7039546338496109917[128] = 0;
   out_7039546338496109917[129] = 0;
   out_7039546338496109917[130] = 0;
   out_7039546338496109917[131] = 0;
   out_7039546338496109917[132] = 0;
   out_7039546338496109917[133] = 1;
   out_7039546338496109917[134] = 0;
   out_7039546338496109917[135] = 0;
   out_7039546338496109917[136] = 0;
   out_7039546338496109917[137] = 0;
   out_7039546338496109917[138] = 0;
   out_7039546338496109917[139] = 0;
   out_7039546338496109917[140] = 0;
   out_7039546338496109917[141] = 0;
   out_7039546338496109917[142] = 0;
   out_7039546338496109917[143] = 0;
   out_7039546338496109917[144] = 0;
   out_7039546338496109917[145] = 0;
   out_7039546338496109917[146] = 0;
   out_7039546338496109917[147] = 0;
   out_7039546338496109917[148] = 0;
   out_7039546338496109917[149] = 0;
   out_7039546338496109917[150] = 0;
   out_7039546338496109917[151] = 0;
   out_7039546338496109917[152] = 1;
   out_7039546338496109917[153] = 0;
   out_7039546338496109917[154] = 0;
   out_7039546338496109917[155] = 0;
   out_7039546338496109917[156] = 0;
   out_7039546338496109917[157] = 0;
   out_7039546338496109917[158] = 0;
   out_7039546338496109917[159] = 0;
   out_7039546338496109917[160] = 0;
   out_7039546338496109917[161] = 0;
   out_7039546338496109917[162] = 0;
   out_7039546338496109917[163] = 0;
   out_7039546338496109917[164] = 0;
   out_7039546338496109917[165] = 0;
   out_7039546338496109917[166] = 0;
   out_7039546338496109917[167] = 0;
   out_7039546338496109917[168] = 0;
   out_7039546338496109917[169] = 0;
   out_7039546338496109917[170] = 0;
   out_7039546338496109917[171] = 1;
   out_7039546338496109917[172] = 0;
   out_7039546338496109917[173] = 0;
   out_7039546338496109917[174] = 0;
   out_7039546338496109917[175] = 0;
   out_7039546338496109917[176] = 0;
   out_7039546338496109917[177] = 0;
   out_7039546338496109917[178] = 0;
   out_7039546338496109917[179] = 0;
   out_7039546338496109917[180] = 0;
   out_7039546338496109917[181] = 0;
   out_7039546338496109917[182] = 0;
   out_7039546338496109917[183] = 0;
   out_7039546338496109917[184] = 0;
   out_7039546338496109917[185] = 0;
   out_7039546338496109917[186] = 0;
   out_7039546338496109917[187] = 0;
   out_7039546338496109917[188] = 0;
   out_7039546338496109917[189] = 0;
   out_7039546338496109917[190] = 1;
   out_7039546338496109917[191] = 0;
   out_7039546338496109917[192] = 0;
   out_7039546338496109917[193] = 0;
   out_7039546338496109917[194] = 0;
   out_7039546338496109917[195] = 0;
   out_7039546338496109917[196] = 0;
   out_7039546338496109917[197] = 0;
   out_7039546338496109917[198] = 0;
   out_7039546338496109917[199] = 0;
   out_7039546338496109917[200] = 0;
   out_7039546338496109917[201] = 0;
   out_7039546338496109917[202] = 0;
   out_7039546338496109917[203] = 0;
   out_7039546338496109917[204] = 0;
   out_7039546338496109917[205] = 0;
   out_7039546338496109917[206] = 0;
   out_7039546338496109917[207] = 0;
   out_7039546338496109917[208] = 0;
   out_7039546338496109917[209] = 1;
   out_7039546338496109917[210] = 0;
   out_7039546338496109917[211] = 0;
   out_7039546338496109917[212] = 0;
   out_7039546338496109917[213] = 0;
   out_7039546338496109917[214] = 0;
   out_7039546338496109917[215] = 0;
   out_7039546338496109917[216] = 0;
   out_7039546338496109917[217] = 0;
   out_7039546338496109917[218] = 0;
   out_7039546338496109917[219] = 0;
   out_7039546338496109917[220] = 0;
   out_7039546338496109917[221] = 0;
   out_7039546338496109917[222] = 0;
   out_7039546338496109917[223] = 0;
   out_7039546338496109917[224] = 0;
   out_7039546338496109917[225] = 0;
   out_7039546338496109917[226] = 0;
   out_7039546338496109917[227] = 0;
   out_7039546338496109917[228] = 1;
   out_7039546338496109917[229] = 0;
   out_7039546338496109917[230] = 0;
   out_7039546338496109917[231] = 0;
   out_7039546338496109917[232] = 0;
   out_7039546338496109917[233] = 0;
   out_7039546338496109917[234] = 0;
   out_7039546338496109917[235] = 0;
   out_7039546338496109917[236] = 0;
   out_7039546338496109917[237] = 0;
   out_7039546338496109917[238] = 0;
   out_7039546338496109917[239] = 0;
   out_7039546338496109917[240] = 0;
   out_7039546338496109917[241] = 0;
   out_7039546338496109917[242] = 0;
   out_7039546338496109917[243] = 0;
   out_7039546338496109917[244] = 0;
   out_7039546338496109917[245] = 0;
   out_7039546338496109917[246] = 0;
   out_7039546338496109917[247] = 1;
   out_7039546338496109917[248] = 0;
   out_7039546338496109917[249] = 0;
   out_7039546338496109917[250] = 0;
   out_7039546338496109917[251] = 0;
   out_7039546338496109917[252] = 0;
   out_7039546338496109917[253] = 0;
   out_7039546338496109917[254] = 0;
   out_7039546338496109917[255] = 0;
   out_7039546338496109917[256] = 0;
   out_7039546338496109917[257] = 0;
   out_7039546338496109917[258] = 0;
   out_7039546338496109917[259] = 0;
   out_7039546338496109917[260] = 0;
   out_7039546338496109917[261] = 0;
   out_7039546338496109917[262] = 0;
   out_7039546338496109917[263] = 0;
   out_7039546338496109917[264] = 0;
   out_7039546338496109917[265] = 0;
   out_7039546338496109917[266] = 1;
   out_7039546338496109917[267] = 0;
   out_7039546338496109917[268] = 0;
   out_7039546338496109917[269] = 0;
   out_7039546338496109917[270] = 0;
   out_7039546338496109917[271] = 0;
   out_7039546338496109917[272] = 0;
   out_7039546338496109917[273] = 0;
   out_7039546338496109917[274] = 0;
   out_7039546338496109917[275] = 0;
   out_7039546338496109917[276] = 0;
   out_7039546338496109917[277] = 0;
   out_7039546338496109917[278] = 0;
   out_7039546338496109917[279] = 0;
   out_7039546338496109917[280] = 0;
   out_7039546338496109917[281] = 0;
   out_7039546338496109917[282] = 0;
   out_7039546338496109917[283] = 0;
   out_7039546338496109917[284] = 0;
   out_7039546338496109917[285] = 1;
   out_7039546338496109917[286] = 0;
   out_7039546338496109917[287] = 0;
   out_7039546338496109917[288] = 0;
   out_7039546338496109917[289] = 0;
   out_7039546338496109917[290] = 0;
   out_7039546338496109917[291] = 0;
   out_7039546338496109917[292] = 0;
   out_7039546338496109917[293] = 0;
   out_7039546338496109917[294] = 0;
   out_7039546338496109917[295] = 0;
   out_7039546338496109917[296] = 0;
   out_7039546338496109917[297] = 0;
   out_7039546338496109917[298] = 0;
   out_7039546338496109917[299] = 0;
   out_7039546338496109917[300] = 0;
   out_7039546338496109917[301] = 0;
   out_7039546338496109917[302] = 0;
   out_7039546338496109917[303] = 0;
   out_7039546338496109917[304] = 1;
   out_7039546338496109917[305] = 0;
   out_7039546338496109917[306] = 0;
   out_7039546338496109917[307] = 0;
   out_7039546338496109917[308] = 0;
   out_7039546338496109917[309] = 0;
   out_7039546338496109917[310] = 0;
   out_7039546338496109917[311] = 0;
   out_7039546338496109917[312] = 0;
   out_7039546338496109917[313] = 0;
   out_7039546338496109917[314] = 0;
   out_7039546338496109917[315] = 0;
   out_7039546338496109917[316] = 0;
   out_7039546338496109917[317] = 0;
   out_7039546338496109917[318] = 0;
   out_7039546338496109917[319] = 0;
   out_7039546338496109917[320] = 0;
   out_7039546338496109917[321] = 0;
   out_7039546338496109917[322] = 0;
   out_7039546338496109917[323] = 1;
}
void h_4(double *state, double *unused, double *out_6238256682213134501) {
   out_6238256682213134501[0] = state[6] + state[9];
   out_6238256682213134501[1] = state[7] + state[10];
   out_6238256682213134501[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6670269481717795971) {
   out_6670269481717795971[0] = 0;
   out_6670269481717795971[1] = 0;
   out_6670269481717795971[2] = 0;
   out_6670269481717795971[3] = 0;
   out_6670269481717795971[4] = 0;
   out_6670269481717795971[5] = 0;
   out_6670269481717795971[6] = 1;
   out_6670269481717795971[7] = 0;
   out_6670269481717795971[8] = 0;
   out_6670269481717795971[9] = 1;
   out_6670269481717795971[10] = 0;
   out_6670269481717795971[11] = 0;
   out_6670269481717795971[12] = 0;
   out_6670269481717795971[13] = 0;
   out_6670269481717795971[14] = 0;
   out_6670269481717795971[15] = 0;
   out_6670269481717795971[16] = 0;
   out_6670269481717795971[17] = 0;
   out_6670269481717795971[18] = 0;
   out_6670269481717795971[19] = 0;
   out_6670269481717795971[20] = 0;
   out_6670269481717795971[21] = 0;
   out_6670269481717795971[22] = 0;
   out_6670269481717795971[23] = 0;
   out_6670269481717795971[24] = 0;
   out_6670269481717795971[25] = 1;
   out_6670269481717795971[26] = 0;
   out_6670269481717795971[27] = 0;
   out_6670269481717795971[28] = 1;
   out_6670269481717795971[29] = 0;
   out_6670269481717795971[30] = 0;
   out_6670269481717795971[31] = 0;
   out_6670269481717795971[32] = 0;
   out_6670269481717795971[33] = 0;
   out_6670269481717795971[34] = 0;
   out_6670269481717795971[35] = 0;
   out_6670269481717795971[36] = 0;
   out_6670269481717795971[37] = 0;
   out_6670269481717795971[38] = 0;
   out_6670269481717795971[39] = 0;
   out_6670269481717795971[40] = 0;
   out_6670269481717795971[41] = 0;
   out_6670269481717795971[42] = 0;
   out_6670269481717795971[43] = 0;
   out_6670269481717795971[44] = 1;
   out_6670269481717795971[45] = 0;
   out_6670269481717795971[46] = 0;
   out_6670269481717795971[47] = 1;
   out_6670269481717795971[48] = 0;
   out_6670269481717795971[49] = 0;
   out_6670269481717795971[50] = 0;
   out_6670269481717795971[51] = 0;
   out_6670269481717795971[52] = 0;
   out_6670269481717795971[53] = 0;
}
void h_10(double *state, double *unused, double *out_8554689296506248669) {
   out_8554689296506248669[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8554689296506248669[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8554689296506248669[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3899569686942810087) {
   out_3899569686942810087[0] = 0;
   out_3899569686942810087[1] = 9.8100000000000005*cos(state[1]);
   out_3899569686942810087[2] = 0;
   out_3899569686942810087[3] = 0;
   out_3899569686942810087[4] = -state[8];
   out_3899569686942810087[5] = state[7];
   out_3899569686942810087[6] = 0;
   out_3899569686942810087[7] = state[5];
   out_3899569686942810087[8] = -state[4];
   out_3899569686942810087[9] = 0;
   out_3899569686942810087[10] = 0;
   out_3899569686942810087[11] = 0;
   out_3899569686942810087[12] = 1;
   out_3899569686942810087[13] = 0;
   out_3899569686942810087[14] = 0;
   out_3899569686942810087[15] = 1;
   out_3899569686942810087[16] = 0;
   out_3899569686942810087[17] = 0;
   out_3899569686942810087[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3899569686942810087[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3899569686942810087[20] = 0;
   out_3899569686942810087[21] = state[8];
   out_3899569686942810087[22] = 0;
   out_3899569686942810087[23] = -state[6];
   out_3899569686942810087[24] = -state[5];
   out_3899569686942810087[25] = 0;
   out_3899569686942810087[26] = state[3];
   out_3899569686942810087[27] = 0;
   out_3899569686942810087[28] = 0;
   out_3899569686942810087[29] = 0;
   out_3899569686942810087[30] = 0;
   out_3899569686942810087[31] = 1;
   out_3899569686942810087[32] = 0;
   out_3899569686942810087[33] = 0;
   out_3899569686942810087[34] = 1;
   out_3899569686942810087[35] = 0;
   out_3899569686942810087[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3899569686942810087[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3899569686942810087[38] = 0;
   out_3899569686942810087[39] = -state[7];
   out_3899569686942810087[40] = state[6];
   out_3899569686942810087[41] = 0;
   out_3899569686942810087[42] = state[4];
   out_3899569686942810087[43] = -state[3];
   out_3899569686942810087[44] = 0;
   out_3899569686942810087[45] = 0;
   out_3899569686942810087[46] = 0;
   out_3899569686942810087[47] = 0;
   out_3899569686942810087[48] = 0;
   out_3899569686942810087[49] = 0;
   out_3899569686942810087[50] = 1;
   out_3899569686942810087[51] = 0;
   out_3899569686942810087[52] = 0;
   out_3899569686942810087[53] = 1;
}
void h_13(double *state, double *unused, double *out_7470317044674482966) {
   out_7470317044674482966[0] = state[3];
   out_7470317044674482966[1] = state[4];
   out_7470317044674482966[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4165843383675054716) {
   out_4165843383675054716[0] = 0;
   out_4165843383675054716[1] = 0;
   out_4165843383675054716[2] = 0;
   out_4165843383675054716[3] = 1;
   out_4165843383675054716[4] = 0;
   out_4165843383675054716[5] = 0;
   out_4165843383675054716[6] = 0;
   out_4165843383675054716[7] = 0;
   out_4165843383675054716[8] = 0;
   out_4165843383675054716[9] = 0;
   out_4165843383675054716[10] = 0;
   out_4165843383675054716[11] = 0;
   out_4165843383675054716[12] = 0;
   out_4165843383675054716[13] = 0;
   out_4165843383675054716[14] = 0;
   out_4165843383675054716[15] = 0;
   out_4165843383675054716[16] = 0;
   out_4165843383675054716[17] = 0;
   out_4165843383675054716[18] = 0;
   out_4165843383675054716[19] = 0;
   out_4165843383675054716[20] = 0;
   out_4165843383675054716[21] = 0;
   out_4165843383675054716[22] = 1;
   out_4165843383675054716[23] = 0;
   out_4165843383675054716[24] = 0;
   out_4165843383675054716[25] = 0;
   out_4165843383675054716[26] = 0;
   out_4165843383675054716[27] = 0;
   out_4165843383675054716[28] = 0;
   out_4165843383675054716[29] = 0;
   out_4165843383675054716[30] = 0;
   out_4165843383675054716[31] = 0;
   out_4165843383675054716[32] = 0;
   out_4165843383675054716[33] = 0;
   out_4165843383675054716[34] = 0;
   out_4165843383675054716[35] = 0;
   out_4165843383675054716[36] = 0;
   out_4165843383675054716[37] = 0;
   out_4165843383675054716[38] = 0;
   out_4165843383675054716[39] = 0;
   out_4165843383675054716[40] = 0;
   out_4165843383675054716[41] = 1;
   out_4165843383675054716[42] = 0;
   out_4165843383675054716[43] = 0;
   out_4165843383675054716[44] = 0;
   out_4165843383675054716[45] = 0;
   out_4165843383675054716[46] = 0;
   out_4165843383675054716[47] = 0;
   out_4165843383675054716[48] = 0;
   out_4165843383675054716[49] = 0;
   out_4165843383675054716[50] = 0;
   out_4165843383675054716[51] = 0;
   out_4165843383675054716[52] = 0;
   out_4165843383675054716[53] = 0;
}
void h_14(double *state, double *unused, double *out_190541954867486421) {
   out_190541954867486421[0] = state[6];
   out_190541954867486421[1] = state[7];
   out_190541954867486421[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7813233735652271116) {
   out_7813233735652271116[0] = 0;
   out_7813233735652271116[1] = 0;
   out_7813233735652271116[2] = 0;
   out_7813233735652271116[3] = 0;
   out_7813233735652271116[4] = 0;
   out_7813233735652271116[5] = 0;
   out_7813233735652271116[6] = 1;
   out_7813233735652271116[7] = 0;
   out_7813233735652271116[8] = 0;
   out_7813233735652271116[9] = 0;
   out_7813233735652271116[10] = 0;
   out_7813233735652271116[11] = 0;
   out_7813233735652271116[12] = 0;
   out_7813233735652271116[13] = 0;
   out_7813233735652271116[14] = 0;
   out_7813233735652271116[15] = 0;
   out_7813233735652271116[16] = 0;
   out_7813233735652271116[17] = 0;
   out_7813233735652271116[18] = 0;
   out_7813233735652271116[19] = 0;
   out_7813233735652271116[20] = 0;
   out_7813233735652271116[21] = 0;
   out_7813233735652271116[22] = 0;
   out_7813233735652271116[23] = 0;
   out_7813233735652271116[24] = 0;
   out_7813233735652271116[25] = 1;
   out_7813233735652271116[26] = 0;
   out_7813233735652271116[27] = 0;
   out_7813233735652271116[28] = 0;
   out_7813233735652271116[29] = 0;
   out_7813233735652271116[30] = 0;
   out_7813233735652271116[31] = 0;
   out_7813233735652271116[32] = 0;
   out_7813233735652271116[33] = 0;
   out_7813233735652271116[34] = 0;
   out_7813233735652271116[35] = 0;
   out_7813233735652271116[36] = 0;
   out_7813233735652271116[37] = 0;
   out_7813233735652271116[38] = 0;
   out_7813233735652271116[39] = 0;
   out_7813233735652271116[40] = 0;
   out_7813233735652271116[41] = 0;
   out_7813233735652271116[42] = 0;
   out_7813233735652271116[43] = 0;
   out_7813233735652271116[44] = 1;
   out_7813233735652271116[45] = 0;
   out_7813233735652271116[46] = 0;
   out_7813233735652271116[47] = 0;
   out_7813233735652271116[48] = 0;
   out_7813233735652271116[49] = 0;
   out_7813233735652271116[50] = 0;
   out_7813233735652271116[51] = 0;
   out_7813233735652271116[52] = 0;
   out_7813233735652271116[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_6479387920473982767) {
  err_fun(nom_x, delta_x, out_6479387920473982767);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7584786125141071754) {
  inv_err_fun(nom_x, true_x, out_7584786125141071754);
}
void pose_H_mod_fun(double *state, double *out_5916108479663083364) {
  H_mod_fun(state, out_5916108479663083364);
}
void pose_f_fun(double *state, double dt, double *out_2670719572429826671) {
  f_fun(state,  dt, out_2670719572429826671);
}
void pose_F_fun(double *state, double dt, double *out_7039546338496109917) {
  F_fun(state,  dt, out_7039546338496109917);
}
void pose_h_4(double *state, double *unused, double *out_6238256682213134501) {
  h_4(state, unused, out_6238256682213134501);
}
void pose_H_4(double *state, double *unused, double *out_6670269481717795971) {
  H_4(state, unused, out_6670269481717795971);
}
void pose_h_10(double *state, double *unused, double *out_8554689296506248669) {
  h_10(state, unused, out_8554689296506248669);
}
void pose_H_10(double *state, double *unused, double *out_3899569686942810087) {
  H_10(state, unused, out_3899569686942810087);
}
void pose_h_13(double *state, double *unused, double *out_7470317044674482966) {
  h_13(state, unused, out_7470317044674482966);
}
void pose_H_13(double *state, double *unused, double *out_4165843383675054716) {
  H_13(state, unused, out_4165843383675054716);
}
void pose_h_14(double *state, double *unused, double *out_190541954867486421) {
  h_14(state, unused, out_190541954867486421);
}
void pose_H_14(double *state, double *unused, double *out_7813233735652271116) {
  H_14(state, unused, out_7813233735652271116);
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
