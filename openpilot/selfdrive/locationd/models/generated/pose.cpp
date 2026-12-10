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
void err_fun(double *nom_x, double *delta_x, double *out_1966381548438924353) {
   out_1966381548438924353[0] = delta_x[0] + nom_x[0];
   out_1966381548438924353[1] = delta_x[1] + nom_x[1];
   out_1966381548438924353[2] = delta_x[2] + nom_x[2];
   out_1966381548438924353[3] = delta_x[3] + nom_x[3];
   out_1966381548438924353[4] = delta_x[4] + nom_x[4];
   out_1966381548438924353[5] = delta_x[5] + nom_x[5];
   out_1966381548438924353[6] = delta_x[6] + nom_x[6];
   out_1966381548438924353[7] = delta_x[7] + nom_x[7];
   out_1966381548438924353[8] = delta_x[8] + nom_x[8];
   out_1966381548438924353[9] = delta_x[9] + nom_x[9];
   out_1966381548438924353[10] = delta_x[10] + nom_x[10];
   out_1966381548438924353[11] = delta_x[11] + nom_x[11];
   out_1966381548438924353[12] = delta_x[12] + nom_x[12];
   out_1966381548438924353[13] = delta_x[13] + nom_x[13];
   out_1966381548438924353[14] = delta_x[14] + nom_x[14];
   out_1966381548438924353[15] = delta_x[15] + nom_x[15];
   out_1966381548438924353[16] = delta_x[16] + nom_x[16];
   out_1966381548438924353[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4785815855514393974) {
   out_4785815855514393974[0] = -nom_x[0] + true_x[0];
   out_4785815855514393974[1] = -nom_x[1] + true_x[1];
   out_4785815855514393974[2] = -nom_x[2] + true_x[2];
   out_4785815855514393974[3] = -nom_x[3] + true_x[3];
   out_4785815855514393974[4] = -nom_x[4] + true_x[4];
   out_4785815855514393974[5] = -nom_x[5] + true_x[5];
   out_4785815855514393974[6] = -nom_x[6] + true_x[6];
   out_4785815855514393974[7] = -nom_x[7] + true_x[7];
   out_4785815855514393974[8] = -nom_x[8] + true_x[8];
   out_4785815855514393974[9] = -nom_x[9] + true_x[9];
   out_4785815855514393974[10] = -nom_x[10] + true_x[10];
   out_4785815855514393974[11] = -nom_x[11] + true_x[11];
   out_4785815855514393974[12] = -nom_x[12] + true_x[12];
   out_4785815855514393974[13] = -nom_x[13] + true_x[13];
   out_4785815855514393974[14] = -nom_x[14] + true_x[14];
   out_4785815855514393974[15] = -nom_x[15] + true_x[15];
   out_4785815855514393974[16] = -nom_x[16] + true_x[16];
   out_4785815855514393974[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6145189507866789458) {
   out_6145189507866789458[0] = 1.0;
   out_6145189507866789458[1] = 0.0;
   out_6145189507866789458[2] = 0.0;
   out_6145189507866789458[3] = 0.0;
   out_6145189507866789458[4] = 0.0;
   out_6145189507866789458[5] = 0.0;
   out_6145189507866789458[6] = 0.0;
   out_6145189507866789458[7] = 0.0;
   out_6145189507866789458[8] = 0.0;
   out_6145189507866789458[9] = 0.0;
   out_6145189507866789458[10] = 0.0;
   out_6145189507866789458[11] = 0.0;
   out_6145189507866789458[12] = 0.0;
   out_6145189507866789458[13] = 0.0;
   out_6145189507866789458[14] = 0.0;
   out_6145189507866789458[15] = 0.0;
   out_6145189507866789458[16] = 0.0;
   out_6145189507866789458[17] = 0.0;
   out_6145189507866789458[18] = 0.0;
   out_6145189507866789458[19] = 1.0;
   out_6145189507866789458[20] = 0.0;
   out_6145189507866789458[21] = 0.0;
   out_6145189507866789458[22] = 0.0;
   out_6145189507866789458[23] = 0.0;
   out_6145189507866789458[24] = 0.0;
   out_6145189507866789458[25] = 0.0;
   out_6145189507866789458[26] = 0.0;
   out_6145189507866789458[27] = 0.0;
   out_6145189507866789458[28] = 0.0;
   out_6145189507866789458[29] = 0.0;
   out_6145189507866789458[30] = 0.0;
   out_6145189507866789458[31] = 0.0;
   out_6145189507866789458[32] = 0.0;
   out_6145189507866789458[33] = 0.0;
   out_6145189507866789458[34] = 0.0;
   out_6145189507866789458[35] = 0.0;
   out_6145189507866789458[36] = 0.0;
   out_6145189507866789458[37] = 0.0;
   out_6145189507866789458[38] = 1.0;
   out_6145189507866789458[39] = 0.0;
   out_6145189507866789458[40] = 0.0;
   out_6145189507866789458[41] = 0.0;
   out_6145189507866789458[42] = 0.0;
   out_6145189507866789458[43] = 0.0;
   out_6145189507866789458[44] = 0.0;
   out_6145189507866789458[45] = 0.0;
   out_6145189507866789458[46] = 0.0;
   out_6145189507866789458[47] = 0.0;
   out_6145189507866789458[48] = 0.0;
   out_6145189507866789458[49] = 0.0;
   out_6145189507866789458[50] = 0.0;
   out_6145189507866789458[51] = 0.0;
   out_6145189507866789458[52] = 0.0;
   out_6145189507866789458[53] = 0.0;
   out_6145189507866789458[54] = 0.0;
   out_6145189507866789458[55] = 0.0;
   out_6145189507866789458[56] = 0.0;
   out_6145189507866789458[57] = 1.0;
   out_6145189507866789458[58] = 0.0;
   out_6145189507866789458[59] = 0.0;
   out_6145189507866789458[60] = 0.0;
   out_6145189507866789458[61] = 0.0;
   out_6145189507866789458[62] = 0.0;
   out_6145189507866789458[63] = 0.0;
   out_6145189507866789458[64] = 0.0;
   out_6145189507866789458[65] = 0.0;
   out_6145189507866789458[66] = 0.0;
   out_6145189507866789458[67] = 0.0;
   out_6145189507866789458[68] = 0.0;
   out_6145189507866789458[69] = 0.0;
   out_6145189507866789458[70] = 0.0;
   out_6145189507866789458[71] = 0.0;
   out_6145189507866789458[72] = 0.0;
   out_6145189507866789458[73] = 0.0;
   out_6145189507866789458[74] = 0.0;
   out_6145189507866789458[75] = 0.0;
   out_6145189507866789458[76] = 1.0;
   out_6145189507866789458[77] = 0.0;
   out_6145189507866789458[78] = 0.0;
   out_6145189507866789458[79] = 0.0;
   out_6145189507866789458[80] = 0.0;
   out_6145189507866789458[81] = 0.0;
   out_6145189507866789458[82] = 0.0;
   out_6145189507866789458[83] = 0.0;
   out_6145189507866789458[84] = 0.0;
   out_6145189507866789458[85] = 0.0;
   out_6145189507866789458[86] = 0.0;
   out_6145189507866789458[87] = 0.0;
   out_6145189507866789458[88] = 0.0;
   out_6145189507866789458[89] = 0.0;
   out_6145189507866789458[90] = 0.0;
   out_6145189507866789458[91] = 0.0;
   out_6145189507866789458[92] = 0.0;
   out_6145189507866789458[93] = 0.0;
   out_6145189507866789458[94] = 0.0;
   out_6145189507866789458[95] = 1.0;
   out_6145189507866789458[96] = 0.0;
   out_6145189507866789458[97] = 0.0;
   out_6145189507866789458[98] = 0.0;
   out_6145189507866789458[99] = 0.0;
   out_6145189507866789458[100] = 0.0;
   out_6145189507866789458[101] = 0.0;
   out_6145189507866789458[102] = 0.0;
   out_6145189507866789458[103] = 0.0;
   out_6145189507866789458[104] = 0.0;
   out_6145189507866789458[105] = 0.0;
   out_6145189507866789458[106] = 0.0;
   out_6145189507866789458[107] = 0.0;
   out_6145189507866789458[108] = 0.0;
   out_6145189507866789458[109] = 0.0;
   out_6145189507866789458[110] = 0.0;
   out_6145189507866789458[111] = 0.0;
   out_6145189507866789458[112] = 0.0;
   out_6145189507866789458[113] = 0.0;
   out_6145189507866789458[114] = 1.0;
   out_6145189507866789458[115] = 0.0;
   out_6145189507866789458[116] = 0.0;
   out_6145189507866789458[117] = 0.0;
   out_6145189507866789458[118] = 0.0;
   out_6145189507866789458[119] = 0.0;
   out_6145189507866789458[120] = 0.0;
   out_6145189507866789458[121] = 0.0;
   out_6145189507866789458[122] = 0.0;
   out_6145189507866789458[123] = 0.0;
   out_6145189507866789458[124] = 0.0;
   out_6145189507866789458[125] = 0.0;
   out_6145189507866789458[126] = 0.0;
   out_6145189507866789458[127] = 0.0;
   out_6145189507866789458[128] = 0.0;
   out_6145189507866789458[129] = 0.0;
   out_6145189507866789458[130] = 0.0;
   out_6145189507866789458[131] = 0.0;
   out_6145189507866789458[132] = 0.0;
   out_6145189507866789458[133] = 1.0;
   out_6145189507866789458[134] = 0.0;
   out_6145189507866789458[135] = 0.0;
   out_6145189507866789458[136] = 0.0;
   out_6145189507866789458[137] = 0.0;
   out_6145189507866789458[138] = 0.0;
   out_6145189507866789458[139] = 0.0;
   out_6145189507866789458[140] = 0.0;
   out_6145189507866789458[141] = 0.0;
   out_6145189507866789458[142] = 0.0;
   out_6145189507866789458[143] = 0.0;
   out_6145189507866789458[144] = 0.0;
   out_6145189507866789458[145] = 0.0;
   out_6145189507866789458[146] = 0.0;
   out_6145189507866789458[147] = 0.0;
   out_6145189507866789458[148] = 0.0;
   out_6145189507866789458[149] = 0.0;
   out_6145189507866789458[150] = 0.0;
   out_6145189507866789458[151] = 0.0;
   out_6145189507866789458[152] = 1.0;
   out_6145189507866789458[153] = 0.0;
   out_6145189507866789458[154] = 0.0;
   out_6145189507866789458[155] = 0.0;
   out_6145189507866789458[156] = 0.0;
   out_6145189507866789458[157] = 0.0;
   out_6145189507866789458[158] = 0.0;
   out_6145189507866789458[159] = 0.0;
   out_6145189507866789458[160] = 0.0;
   out_6145189507866789458[161] = 0.0;
   out_6145189507866789458[162] = 0.0;
   out_6145189507866789458[163] = 0.0;
   out_6145189507866789458[164] = 0.0;
   out_6145189507866789458[165] = 0.0;
   out_6145189507866789458[166] = 0.0;
   out_6145189507866789458[167] = 0.0;
   out_6145189507866789458[168] = 0.0;
   out_6145189507866789458[169] = 0.0;
   out_6145189507866789458[170] = 0.0;
   out_6145189507866789458[171] = 1.0;
   out_6145189507866789458[172] = 0.0;
   out_6145189507866789458[173] = 0.0;
   out_6145189507866789458[174] = 0.0;
   out_6145189507866789458[175] = 0.0;
   out_6145189507866789458[176] = 0.0;
   out_6145189507866789458[177] = 0.0;
   out_6145189507866789458[178] = 0.0;
   out_6145189507866789458[179] = 0.0;
   out_6145189507866789458[180] = 0.0;
   out_6145189507866789458[181] = 0.0;
   out_6145189507866789458[182] = 0.0;
   out_6145189507866789458[183] = 0.0;
   out_6145189507866789458[184] = 0.0;
   out_6145189507866789458[185] = 0.0;
   out_6145189507866789458[186] = 0.0;
   out_6145189507866789458[187] = 0.0;
   out_6145189507866789458[188] = 0.0;
   out_6145189507866789458[189] = 0.0;
   out_6145189507866789458[190] = 1.0;
   out_6145189507866789458[191] = 0.0;
   out_6145189507866789458[192] = 0.0;
   out_6145189507866789458[193] = 0.0;
   out_6145189507866789458[194] = 0.0;
   out_6145189507866789458[195] = 0.0;
   out_6145189507866789458[196] = 0.0;
   out_6145189507866789458[197] = 0.0;
   out_6145189507866789458[198] = 0.0;
   out_6145189507866789458[199] = 0.0;
   out_6145189507866789458[200] = 0.0;
   out_6145189507866789458[201] = 0.0;
   out_6145189507866789458[202] = 0.0;
   out_6145189507866789458[203] = 0.0;
   out_6145189507866789458[204] = 0.0;
   out_6145189507866789458[205] = 0.0;
   out_6145189507866789458[206] = 0.0;
   out_6145189507866789458[207] = 0.0;
   out_6145189507866789458[208] = 0.0;
   out_6145189507866789458[209] = 1.0;
   out_6145189507866789458[210] = 0.0;
   out_6145189507866789458[211] = 0.0;
   out_6145189507866789458[212] = 0.0;
   out_6145189507866789458[213] = 0.0;
   out_6145189507866789458[214] = 0.0;
   out_6145189507866789458[215] = 0.0;
   out_6145189507866789458[216] = 0.0;
   out_6145189507866789458[217] = 0.0;
   out_6145189507866789458[218] = 0.0;
   out_6145189507866789458[219] = 0.0;
   out_6145189507866789458[220] = 0.0;
   out_6145189507866789458[221] = 0.0;
   out_6145189507866789458[222] = 0.0;
   out_6145189507866789458[223] = 0.0;
   out_6145189507866789458[224] = 0.0;
   out_6145189507866789458[225] = 0.0;
   out_6145189507866789458[226] = 0.0;
   out_6145189507866789458[227] = 0.0;
   out_6145189507866789458[228] = 1.0;
   out_6145189507866789458[229] = 0.0;
   out_6145189507866789458[230] = 0.0;
   out_6145189507866789458[231] = 0.0;
   out_6145189507866789458[232] = 0.0;
   out_6145189507866789458[233] = 0.0;
   out_6145189507866789458[234] = 0.0;
   out_6145189507866789458[235] = 0.0;
   out_6145189507866789458[236] = 0.0;
   out_6145189507866789458[237] = 0.0;
   out_6145189507866789458[238] = 0.0;
   out_6145189507866789458[239] = 0.0;
   out_6145189507866789458[240] = 0.0;
   out_6145189507866789458[241] = 0.0;
   out_6145189507866789458[242] = 0.0;
   out_6145189507866789458[243] = 0.0;
   out_6145189507866789458[244] = 0.0;
   out_6145189507866789458[245] = 0.0;
   out_6145189507866789458[246] = 0.0;
   out_6145189507866789458[247] = 1.0;
   out_6145189507866789458[248] = 0.0;
   out_6145189507866789458[249] = 0.0;
   out_6145189507866789458[250] = 0.0;
   out_6145189507866789458[251] = 0.0;
   out_6145189507866789458[252] = 0.0;
   out_6145189507866789458[253] = 0.0;
   out_6145189507866789458[254] = 0.0;
   out_6145189507866789458[255] = 0.0;
   out_6145189507866789458[256] = 0.0;
   out_6145189507866789458[257] = 0.0;
   out_6145189507866789458[258] = 0.0;
   out_6145189507866789458[259] = 0.0;
   out_6145189507866789458[260] = 0.0;
   out_6145189507866789458[261] = 0.0;
   out_6145189507866789458[262] = 0.0;
   out_6145189507866789458[263] = 0.0;
   out_6145189507866789458[264] = 0.0;
   out_6145189507866789458[265] = 0.0;
   out_6145189507866789458[266] = 1.0;
   out_6145189507866789458[267] = 0.0;
   out_6145189507866789458[268] = 0.0;
   out_6145189507866789458[269] = 0.0;
   out_6145189507866789458[270] = 0.0;
   out_6145189507866789458[271] = 0.0;
   out_6145189507866789458[272] = 0.0;
   out_6145189507866789458[273] = 0.0;
   out_6145189507866789458[274] = 0.0;
   out_6145189507866789458[275] = 0.0;
   out_6145189507866789458[276] = 0.0;
   out_6145189507866789458[277] = 0.0;
   out_6145189507866789458[278] = 0.0;
   out_6145189507866789458[279] = 0.0;
   out_6145189507866789458[280] = 0.0;
   out_6145189507866789458[281] = 0.0;
   out_6145189507866789458[282] = 0.0;
   out_6145189507866789458[283] = 0.0;
   out_6145189507866789458[284] = 0.0;
   out_6145189507866789458[285] = 1.0;
   out_6145189507866789458[286] = 0.0;
   out_6145189507866789458[287] = 0.0;
   out_6145189507866789458[288] = 0.0;
   out_6145189507866789458[289] = 0.0;
   out_6145189507866789458[290] = 0.0;
   out_6145189507866789458[291] = 0.0;
   out_6145189507866789458[292] = 0.0;
   out_6145189507866789458[293] = 0.0;
   out_6145189507866789458[294] = 0.0;
   out_6145189507866789458[295] = 0.0;
   out_6145189507866789458[296] = 0.0;
   out_6145189507866789458[297] = 0.0;
   out_6145189507866789458[298] = 0.0;
   out_6145189507866789458[299] = 0.0;
   out_6145189507866789458[300] = 0.0;
   out_6145189507866789458[301] = 0.0;
   out_6145189507866789458[302] = 0.0;
   out_6145189507866789458[303] = 0.0;
   out_6145189507866789458[304] = 1.0;
   out_6145189507866789458[305] = 0.0;
   out_6145189507866789458[306] = 0.0;
   out_6145189507866789458[307] = 0.0;
   out_6145189507866789458[308] = 0.0;
   out_6145189507866789458[309] = 0.0;
   out_6145189507866789458[310] = 0.0;
   out_6145189507866789458[311] = 0.0;
   out_6145189507866789458[312] = 0.0;
   out_6145189507866789458[313] = 0.0;
   out_6145189507866789458[314] = 0.0;
   out_6145189507866789458[315] = 0.0;
   out_6145189507866789458[316] = 0.0;
   out_6145189507866789458[317] = 0.0;
   out_6145189507866789458[318] = 0.0;
   out_6145189507866789458[319] = 0.0;
   out_6145189507866789458[320] = 0.0;
   out_6145189507866789458[321] = 0.0;
   out_6145189507866789458[322] = 0.0;
   out_6145189507866789458[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_719994597257404476) {
   out_719994597257404476[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_719994597257404476[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_719994597257404476[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_719994597257404476[3] = dt*state[12] + state[3];
   out_719994597257404476[4] = dt*state[13] + state[4];
   out_719994597257404476[5] = dt*state[14] + state[5];
   out_719994597257404476[6] = state[6];
   out_719994597257404476[7] = state[7];
   out_719994597257404476[8] = state[8];
   out_719994597257404476[9] = state[9];
   out_719994597257404476[10] = state[10];
   out_719994597257404476[11] = state[11];
   out_719994597257404476[12] = state[12];
   out_719994597257404476[13] = state[13];
   out_719994597257404476[14] = state[14];
   out_719994597257404476[15] = state[15];
   out_719994597257404476[16] = state[16];
   out_719994597257404476[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5833514177048094563) {
   out_5833514177048094563[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5833514177048094563[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5833514177048094563[2] = 0;
   out_5833514177048094563[3] = 0;
   out_5833514177048094563[4] = 0;
   out_5833514177048094563[5] = 0;
   out_5833514177048094563[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5833514177048094563[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5833514177048094563[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5833514177048094563[9] = 0;
   out_5833514177048094563[10] = 0;
   out_5833514177048094563[11] = 0;
   out_5833514177048094563[12] = 0;
   out_5833514177048094563[13] = 0;
   out_5833514177048094563[14] = 0;
   out_5833514177048094563[15] = 0;
   out_5833514177048094563[16] = 0;
   out_5833514177048094563[17] = 0;
   out_5833514177048094563[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5833514177048094563[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5833514177048094563[20] = 0;
   out_5833514177048094563[21] = 0;
   out_5833514177048094563[22] = 0;
   out_5833514177048094563[23] = 0;
   out_5833514177048094563[24] = 0;
   out_5833514177048094563[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5833514177048094563[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5833514177048094563[27] = 0;
   out_5833514177048094563[28] = 0;
   out_5833514177048094563[29] = 0;
   out_5833514177048094563[30] = 0;
   out_5833514177048094563[31] = 0;
   out_5833514177048094563[32] = 0;
   out_5833514177048094563[33] = 0;
   out_5833514177048094563[34] = 0;
   out_5833514177048094563[35] = 0;
   out_5833514177048094563[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5833514177048094563[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5833514177048094563[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5833514177048094563[39] = 0;
   out_5833514177048094563[40] = 0;
   out_5833514177048094563[41] = 0;
   out_5833514177048094563[42] = 0;
   out_5833514177048094563[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5833514177048094563[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5833514177048094563[45] = 0;
   out_5833514177048094563[46] = 0;
   out_5833514177048094563[47] = 0;
   out_5833514177048094563[48] = 0;
   out_5833514177048094563[49] = 0;
   out_5833514177048094563[50] = 0;
   out_5833514177048094563[51] = 0;
   out_5833514177048094563[52] = 0;
   out_5833514177048094563[53] = 0;
   out_5833514177048094563[54] = 0;
   out_5833514177048094563[55] = 0;
   out_5833514177048094563[56] = 0;
   out_5833514177048094563[57] = 1;
   out_5833514177048094563[58] = 0;
   out_5833514177048094563[59] = 0;
   out_5833514177048094563[60] = 0;
   out_5833514177048094563[61] = 0;
   out_5833514177048094563[62] = 0;
   out_5833514177048094563[63] = 0;
   out_5833514177048094563[64] = 0;
   out_5833514177048094563[65] = 0;
   out_5833514177048094563[66] = dt;
   out_5833514177048094563[67] = 0;
   out_5833514177048094563[68] = 0;
   out_5833514177048094563[69] = 0;
   out_5833514177048094563[70] = 0;
   out_5833514177048094563[71] = 0;
   out_5833514177048094563[72] = 0;
   out_5833514177048094563[73] = 0;
   out_5833514177048094563[74] = 0;
   out_5833514177048094563[75] = 0;
   out_5833514177048094563[76] = 1;
   out_5833514177048094563[77] = 0;
   out_5833514177048094563[78] = 0;
   out_5833514177048094563[79] = 0;
   out_5833514177048094563[80] = 0;
   out_5833514177048094563[81] = 0;
   out_5833514177048094563[82] = 0;
   out_5833514177048094563[83] = 0;
   out_5833514177048094563[84] = 0;
   out_5833514177048094563[85] = dt;
   out_5833514177048094563[86] = 0;
   out_5833514177048094563[87] = 0;
   out_5833514177048094563[88] = 0;
   out_5833514177048094563[89] = 0;
   out_5833514177048094563[90] = 0;
   out_5833514177048094563[91] = 0;
   out_5833514177048094563[92] = 0;
   out_5833514177048094563[93] = 0;
   out_5833514177048094563[94] = 0;
   out_5833514177048094563[95] = 1;
   out_5833514177048094563[96] = 0;
   out_5833514177048094563[97] = 0;
   out_5833514177048094563[98] = 0;
   out_5833514177048094563[99] = 0;
   out_5833514177048094563[100] = 0;
   out_5833514177048094563[101] = 0;
   out_5833514177048094563[102] = 0;
   out_5833514177048094563[103] = 0;
   out_5833514177048094563[104] = dt;
   out_5833514177048094563[105] = 0;
   out_5833514177048094563[106] = 0;
   out_5833514177048094563[107] = 0;
   out_5833514177048094563[108] = 0;
   out_5833514177048094563[109] = 0;
   out_5833514177048094563[110] = 0;
   out_5833514177048094563[111] = 0;
   out_5833514177048094563[112] = 0;
   out_5833514177048094563[113] = 0;
   out_5833514177048094563[114] = 1;
   out_5833514177048094563[115] = 0;
   out_5833514177048094563[116] = 0;
   out_5833514177048094563[117] = 0;
   out_5833514177048094563[118] = 0;
   out_5833514177048094563[119] = 0;
   out_5833514177048094563[120] = 0;
   out_5833514177048094563[121] = 0;
   out_5833514177048094563[122] = 0;
   out_5833514177048094563[123] = 0;
   out_5833514177048094563[124] = 0;
   out_5833514177048094563[125] = 0;
   out_5833514177048094563[126] = 0;
   out_5833514177048094563[127] = 0;
   out_5833514177048094563[128] = 0;
   out_5833514177048094563[129] = 0;
   out_5833514177048094563[130] = 0;
   out_5833514177048094563[131] = 0;
   out_5833514177048094563[132] = 0;
   out_5833514177048094563[133] = 1;
   out_5833514177048094563[134] = 0;
   out_5833514177048094563[135] = 0;
   out_5833514177048094563[136] = 0;
   out_5833514177048094563[137] = 0;
   out_5833514177048094563[138] = 0;
   out_5833514177048094563[139] = 0;
   out_5833514177048094563[140] = 0;
   out_5833514177048094563[141] = 0;
   out_5833514177048094563[142] = 0;
   out_5833514177048094563[143] = 0;
   out_5833514177048094563[144] = 0;
   out_5833514177048094563[145] = 0;
   out_5833514177048094563[146] = 0;
   out_5833514177048094563[147] = 0;
   out_5833514177048094563[148] = 0;
   out_5833514177048094563[149] = 0;
   out_5833514177048094563[150] = 0;
   out_5833514177048094563[151] = 0;
   out_5833514177048094563[152] = 1;
   out_5833514177048094563[153] = 0;
   out_5833514177048094563[154] = 0;
   out_5833514177048094563[155] = 0;
   out_5833514177048094563[156] = 0;
   out_5833514177048094563[157] = 0;
   out_5833514177048094563[158] = 0;
   out_5833514177048094563[159] = 0;
   out_5833514177048094563[160] = 0;
   out_5833514177048094563[161] = 0;
   out_5833514177048094563[162] = 0;
   out_5833514177048094563[163] = 0;
   out_5833514177048094563[164] = 0;
   out_5833514177048094563[165] = 0;
   out_5833514177048094563[166] = 0;
   out_5833514177048094563[167] = 0;
   out_5833514177048094563[168] = 0;
   out_5833514177048094563[169] = 0;
   out_5833514177048094563[170] = 0;
   out_5833514177048094563[171] = 1;
   out_5833514177048094563[172] = 0;
   out_5833514177048094563[173] = 0;
   out_5833514177048094563[174] = 0;
   out_5833514177048094563[175] = 0;
   out_5833514177048094563[176] = 0;
   out_5833514177048094563[177] = 0;
   out_5833514177048094563[178] = 0;
   out_5833514177048094563[179] = 0;
   out_5833514177048094563[180] = 0;
   out_5833514177048094563[181] = 0;
   out_5833514177048094563[182] = 0;
   out_5833514177048094563[183] = 0;
   out_5833514177048094563[184] = 0;
   out_5833514177048094563[185] = 0;
   out_5833514177048094563[186] = 0;
   out_5833514177048094563[187] = 0;
   out_5833514177048094563[188] = 0;
   out_5833514177048094563[189] = 0;
   out_5833514177048094563[190] = 1;
   out_5833514177048094563[191] = 0;
   out_5833514177048094563[192] = 0;
   out_5833514177048094563[193] = 0;
   out_5833514177048094563[194] = 0;
   out_5833514177048094563[195] = 0;
   out_5833514177048094563[196] = 0;
   out_5833514177048094563[197] = 0;
   out_5833514177048094563[198] = 0;
   out_5833514177048094563[199] = 0;
   out_5833514177048094563[200] = 0;
   out_5833514177048094563[201] = 0;
   out_5833514177048094563[202] = 0;
   out_5833514177048094563[203] = 0;
   out_5833514177048094563[204] = 0;
   out_5833514177048094563[205] = 0;
   out_5833514177048094563[206] = 0;
   out_5833514177048094563[207] = 0;
   out_5833514177048094563[208] = 0;
   out_5833514177048094563[209] = 1;
   out_5833514177048094563[210] = 0;
   out_5833514177048094563[211] = 0;
   out_5833514177048094563[212] = 0;
   out_5833514177048094563[213] = 0;
   out_5833514177048094563[214] = 0;
   out_5833514177048094563[215] = 0;
   out_5833514177048094563[216] = 0;
   out_5833514177048094563[217] = 0;
   out_5833514177048094563[218] = 0;
   out_5833514177048094563[219] = 0;
   out_5833514177048094563[220] = 0;
   out_5833514177048094563[221] = 0;
   out_5833514177048094563[222] = 0;
   out_5833514177048094563[223] = 0;
   out_5833514177048094563[224] = 0;
   out_5833514177048094563[225] = 0;
   out_5833514177048094563[226] = 0;
   out_5833514177048094563[227] = 0;
   out_5833514177048094563[228] = 1;
   out_5833514177048094563[229] = 0;
   out_5833514177048094563[230] = 0;
   out_5833514177048094563[231] = 0;
   out_5833514177048094563[232] = 0;
   out_5833514177048094563[233] = 0;
   out_5833514177048094563[234] = 0;
   out_5833514177048094563[235] = 0;
   out_5833514177048094563[236] = 0;
   out_5833514177048094563[237] = 0;
   out_5833514177048094563[238] = 0;
   out_5833514177048094563[239] = 0;
   out_5833514177048094563[240] = 0;
   out_5833514177048094563[241] = 0;
   out_5833514177048094563[242] = 0;
   out_5833514177048094563[243] = 0;
   out_5833514177048094563[244] = 0;
   out_5833514177048094563[245] = 0;
   out_5833514177048094563[246] = 0;
   out_5833514177048094563[247] = 1;
   out_5833514177048094563[248] = 0;
   out_5833514177048094563[249] = 0;
   out_5833514177048094563[250] = 0;
   out_5833514177048094563[251] = 0;
   out_5833514177048094563[252] = 0;
   out_5833514177048094563[253] = 0;
   out_5833514177048094563[254] = 0;
   out_5833514177048094563[255] = 0;
   out_5833514177048094563[256] = 0;
   out_5833514177048094563[257] = 0;
   out_5833514177048094563[258] = 0;
   out_5833514177048094563[259] = 0;
   out_5833514177048094563[260] = 0;
   out_5833514177048094563[261] = 0;
   out_5833514177048094563[262] = 0;
   out_5833514177048094563[263] = 0;
   out_5833514177048094563[264] = 0;
   out_5833514177048094563[265] = 0;
   out_5833514177048094563[266] = 1;
   out_5833514177048094563[267] = 0;
   out_5833514177048094563[268] = 0;
   out_5833514177048094563[269] = 0;
   out_5833514177048094563[270] = 0;
   out_5833514177048094563[271] = 0;
   out_5833514177048094563[272] = 0;
   out_5833514177048094563[273] = 0;
   out_5833514177048094563[274] = 0;
   out_5833514177048094563[275] = 0;
   out_5833514177048094563[276] = 0;
   out_5833514177048094563[277] = 0;
   out_5833514177048094563[278] = 0;
   out_5833514177048094563[279] = 0;
   out_5833514177048094563[280] = 0;
   out_5833514177048094563[281] = 0;
   out_5833514177048094563[282] = 0;
   out_5833514177048094563[283] = 0;
   out_5833514177048094563[284] = 0;
   out_5833514177048094563[285] = 1;
   out_5833514177048094563[286] = 0;
   out_5833514177048094563[287] = 0;
   out_5833514177048094563[288] = 0;
   out_5833514177048094563[289] = 0;
   out_5833514177048094563[290] = 0;
   out_5833514177048094563[291] = 0;
   out_5833514177048094563[292] = 0;
   out_5833514177048094563[293] = 0;
   out_5833514177048094563[294] = 0;
   out_5833514177048094563[295] = 0;
   out_5833514177048094563[296] = 0;
   out_5833514177048094563[297] = 0;
   out_5833514177048094563[298] = 0;
   out_5833514177048094563[299] = 0;
   out_5833514177048094563[300] = 0;
   out_5833514177048094563[301] = 0;
   out_5833514177048094563[302] = 0;
   out_5833514177048094563[303] = 0;
   out_5833514177048094563[304] = 1;
   out_5833514177048094563[305] = 0;
   out_5833514177048094563[306] = 0;
   out_5833514177048094563[307] = 0;
   out_5833514177048094563[308] = 0;
   out_5833514177048094563[309] = 0;
   out_5833514177048094563[310] = 0;
   out_5833514177048094563[311] = 0;
   out_5833514177048094563[312] = 0;
   out_5833514177048094563[313] = 0;
   out_5833514177048094563[314] = 0;
   out_5833514177048094563[315] = 0;
   out_5833514177048094563[316] = 0;
   out_5833514177048094563[317] = 0;
   out_5833514177048094563[318] = 0;
   out_5833514177048094563[319] = 0;
   out_5833514177048094563[320] = 0;
   out_5833514177048094563[321] = 0;
   out_5833514177048094563[322] = 0;
   out_5833514177048094563[323] = 1;
}
void h_4(double *state, double *unused, double *out_6259001901815330632) {
   out_6259001901815330632[0] = state[6] + state[9];
   out_6259001901815330632[1] = state[7] + state[10];
   out_6259001901815330632[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6453472759090803437) {
   out_6453472759090803437[0] = 0;
   out_6453472759090803437[1] = 0;
   out_6453472759090803437[2] = 0;
   out_6453472759090803437[3] = 0;
   out_6453472759090803437[4] = 0;
   out_6453472759090803437[5] = 0;
   out_6453472759090803437[6] = 1;
   out_6453472759090803437[7] = 0;
   out_6453472759090803437[8] = 0;
   out_6453472759090803437[9] = 1;
   out_6453472759090803437[10] = 0;
   out_6453472759090803437[11] = 0;
   out_6453472759090803437[12] = 0;
   out_6453472759090803437[13] = 0;
   out_6453472759090803437[14] = 0;
   out_6453472759090803437[15] = 0;
   out_6453472759090803437[16] = 0;
   out_6453472759090803437[17] = 0;
   out_6453472759090803437[18] = 0;
   out_6453472759090803437[19] = 0;
   out_6453472759090803437[20] = 0;
   out_6453472759090803437[21] = 0;
   out_6453472759090803437[22] = 0;
   out_6453472759090803437[23] = 0;
   out_6453472759090803437[24] = 0;
   out_6453472759090803437[25] = 1;
   out_6453472759090803437[26] = 0;
   out_6453472759090803437[27] = 0;
   out_6453472759090803437[28] = 1;
   out_6453472759090803437[29] = 0;
   out_6453472759090803437[30] = 0;
   out_6453472759090803437[31] = 0;
   out_6453472759090803437[32] = 0;
   out_6453472759090803437[33] = 0;
   out_6453472759090803437[34] = 0;
   out_6453472759090803437[35] = 0;
   out_6453472759090803437[36] = 0;
   out_6453472759090803437[37] = 0;
   out_6453472759090803437[38] = 0;
   out_6453472759090803437[39] = 0;
   out_6453472759090803437[40] = 0;
   out_6453472759090803437[41] = 0;
   out_6453472759090803437[42] = 0;
   out_6453472759090803437[43] = 0;
   out_6453472759090803437[44] = 1;
   out_6453472759090803437[45] = 0;
   out_6453472759090803437[46] = 0;
   out_6453472759090803437[47] = 1;
   out_6453472759090803437[48] = 0;
   out_6453472759090803437[49] = 0;
   out_6453472759090803437[50] = 0;
   out_6453472759090803437[51] = 0;
   out_6453472759090803437[52] = 0;
   out_6453472759090803437[53] = 0;
}
void h_10(double *state, double *unused, double *out_978977112703644112) {
   out_978977112703644112[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_978977112703644112[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_978977112703644112[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2052292642938541114) {
   out_2052292642938541114[0] = 0;
   out_2052292642938541114[1] = 9.8100000000000005*cos(state[1]);
   out_2052292642938541114[2] = 0;
   out_2052292642938541114[3] = 0;
   out_2052292642938541114[4] = -state[8];
   out_2052292642938541114[5] = state[7];
   out_2052292642938541114[6] = 0;
   out_2052292642938541114[7] = state[5];
   out_2052292642938541114[8] = -state[4];
   out_2052292642938541114[9] = 0;
   out_2052292642938541114[10] = 0;
   out_2052292642938541114[11] = 0;
   out_2052292642938541114[12] = 1;
   out_2052292642938541114[13] = 0;
   out_2052292642938541114[14] = 0;
   out_2052292642938541114[15] = 1;
   out_2052292642938541114[16] = 0;
   out_2052292642938541114[17] = 0;
   out_2052292642938541114[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2052292642938541114[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2052292642938541114[20] = 0;
   out_2052292642938541114[21] = state[8];
   out_2052292642938541114[22] = 0;
   out_2052292642938541114[23] = -state[6];
   out_2052292642938541114[24] = -state[5];
   out_2052292642938541114[25] = 0;
   out_2052292642938541114[26] = state[3];
   out_2052292642938541114[27] = 0;
   out_2052292642938541114[28] = 0;
   out_2052292642938541114[29] = 0;
   out_2052292642938541114[30] = 0;
   out_2052292642938541114[31] = 1;
   out_2052292642938541114[32] = 0;
   out_2052292642938541114[33] = 0;
   out_2052292642938541114[34] = 1;
   out_2052292642938541114[35] = 0;
   out_2052292642938541114[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2052292642938541114[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2052292642938541114[38] = 0;
   out_2052292642938541114[39] = -state[7];
   out_2052292642938541114[40] = state[6];
   out_2052292642938541114[41] = 0;
   out_2052292642938541114[42] = state[4];
   out_2052292642938541114[43] = -state[3];
   out_2052292642938541114[44] = 0;
   out_2052292642938541114[45] = 0;
   out_2052292642938541114[46] = 0;
   out_2052292642938541114[47] = 0;
   out_2052292642938541114[48] = 0;
   out_2052292642938541114[49] = 0;
   out_2052292642938541114[50] = 1;
   out_2052292642938541114[51] = 0;
   out_2052292642938541114[52] = 0;
   out_2052292642938541114[53] = 1;
}
void h_13(double *state, double *unused, double *out_1476303959010760821) {
   out_1476303959010760821[0] = state[3];
   out_1476303959010760821[1] = state[4];
   out_1476303959010760821[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8780997489286415378) {
   out_8780997489286415378[0] = 0;
   out_8780997489286415378[1] = 0;
   out_8780997489286415378[2] = 0;
   out_8780997489286415378[3] = 1;
   out_8780997489286415378[4] = 0;
   out_8780997489286415378[5] = 0;
   out_8780997489286415378[6] = 0;
   out_8780997489286415378[7] = 0;
   out_8780997489286415378[8] = 0;
   out_8780997489286415378[9] = 0;
   out_8780997489286415378[10] = 0;
   out_8780997489286415378[11] = 0;
   out_8780997489286415378[12] = 0;
   out_8780997489286415378[13] = 0;
   out_8780997489286415378[14] = 0;
   out_8780997489286415378[15] = 0;
   out_8780997489286415378[16] = 0;
   out_8780997489286415378[17] = 0;
   out_8780997489286415378[18] = 0;
   out_8780997489286415378[19] = 0;
   out_8780997489286415378[20] = 0;
   out_8780997489286415378[21] = 0;
   out_8780997489286415378[22] = 1;
   out_8780997489286415378[23] = 0;
   out_8780997489286415378[24] = 0;
   out_8780997489286415378[25] = 0;
   out_8780997489286415378[26] = 0;
   out_8780997489286415378[27] = 0;
   out_8780997489286415378[28] = 0;
   out_8780997489286415378[29] = 0;
   out_8780997489286415378[30] = 0;
   out_8780997489286415378[31] = 0;
   out_8780997489286415378[32] = 0;
   out_8780997489286415378[33] = 0;
   out_8780997489286415378[34] = 0;
   out_8780997489286415378[35] = 0;
   out_8780997489286415378[36] = 0;
   out_8780997489286415378[37] = 0;
   out_8780997489286415378[38] = 0;
   out_8780997489286415378[39] = 0;
   out_8780997489286415378[40] = 0;
   out_8780997489286415378[41] = 1;
   out_8780997489286415378[42] = 0;
   out_8780997489286415378[43] = 0;
   out_8780997489286415378[44] = 0;
   out_8780997489286415378[45] = 0;
   out_8780997489286415378[46] = 0;
   out_8780997489286415378[47] = 0;
   out_8780997489286415378[48] = 0;
   out_8780997489286415378[49] = 0;
   out_8780997489286415378[50] = 0;
   out_8780997489286415378[51] = 0;
   out_8780997489286415378[52] = 0;
   out_8780997489286415378[53] = 0;
}
void h_14(double *state, double *unused, double *out_7939228692547579700) {
   out_7939228692547579700[0] = state[6];
   out_7939228692547579700[1] = state[7];
   out_7939228692547579700[2] = state[8];
}
void H_14(double *state, double *unused, double *out_8030030458279263650) {
   out_8030030458279263650[0] = 0;
   out_8030030458279263650[1] = 0;
   out_8030030458279263650[2] = 0;
   out_8030030458279263650[3] = 0;
   out_8030030458279263650[4] = 0;
   out_8030030458279263650[5] = 0;
   out_8030030458279263650[6] = 1;
   out_8030030458279263650[7] = 0;
   out_8030030458279263650[8] = 0;
   out_8030030458279263650[9] = 0;
   out_8030030458279263650[10] = 0;
   out_8030030458279263650[11] = 0;
   out_8030030458279263650[12] = 0;
   out_8030030458279263650[13] = 0;
   out_8030030458279263650[14] = 0;
   out_8030030458279263650[15] = 0;
   out_8030030458279263650[16] = 0;
   out_8030030458279263650[17] = 0;
   out_8030030458279263650[18] = 0;
   out_8030030458279263650[19] = 0;
   out_8030030458279263650[20] = 0;
   out_8030030458279263650[21] = 0;
   out_8030030458279263650[22] = 0;
   out_8030030458279263650[23] = 0;
   out_8030030458279263650[24] = 0;
   out_8030030458279263650[25] = 1;
   out_8030030458279263650[26] = 0;
   out_8030030458279263650[27] = 0;
   out_8030030458279263650[28] = 0;
   out_8030030458279263650[29] = 0;
   out_8030030458279263650[30] = 0;
   out_8030030458279263650[31] = 0;
   out_8030030458279263650[32] = 0;
   out_8030030458279263650[33] = 0;
   out_8030030458279263650[34] = 0;
   out_8030030458279263650[35] = 0;
   out_8030030458279263650[36] = 0;
   out_8030030458279263650[37] = 0;
   out_8030030458279263650[38] = 0;
   out_8030030458279263650[39] = 0;
   out_8030030458279263650[40] = 0;
   out_8030030458279263650[41] = 0;
   out_8030030458279263650[42] = 0;
   out_8030030458279263650[43] = 0;
   out_8030030458279263650[44] = 1;
   out_8030030458279263650[45] = 0;
   out_8030030458279263650[46] = 0;
   out_8030030458279263650[47] = 0;
   out_8030030458279263650[48] = 0;
   out_8030030458279263650[49] = 0;
   out_8030030458279263650[50] = 0;
   out_8030030458279263650[51] = 0;
   out_8030030458279263650[52] = 0;
   out_8030030458279263650[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1966381548438924353) {
  err_fun(nom_x, delta_x, out_1966381548438924353);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4785815855514393974) {
  inv_err_fun(nom_x, true_x, out_4785815855514393974);
}
void pose_H_mod_fun(double *state, double *out_6145189507866789458) {
  H_mod_fun(state, out_6145189507866789458);
}
void pose_f_fun(double *state, double dt, double *out_719994597257404476) {
  f_fun(state,  dt, out_719994597257404476);
}
void pose_F_fun(double *state, double dt, double *out_5833514177048094563) {
  F_fun(state,  dt, out_5833514177048094563);
}
void pose_h_4(double *state, double *unused, double *out_6259001901815330632) {
  h_4(state, unused, out_6259001901815330632);
}
void pose_H_4(double *state, double *unused, double *out_6453472759090803437) {
  H_4(state, unused, out_6453472759090803437);
}
void pose_h_10(double *state, double *unused, double *out_978977112703644112) {
  h_10(state, unused, out_978977112703644112);
}
void pose_H_10(double *state, double *unused, double *out_2052292642938541114) {
  H_10(state, unused, out_2052292642938541114);
}
void pose_h_13(double *state, double *unused, double *out_1476303959010760821) {
  h_13(state, unused, out_1476303959010760821);
}
void pose_H_13(double *state, double *unused, double *out_8780997489286415378) {
  H_13(state, unused, out_8780997489286415378);
}
void pose_h_14(double *state, double *unused, double *out_7939228692547579700) {
  h_14(state, unused, out_7939228692547579700);
}
void pose_H_14(double *state, double *unused, double *out_8030030458279263650) {
  H_14(state, unused, out_8030030458279263650);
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
