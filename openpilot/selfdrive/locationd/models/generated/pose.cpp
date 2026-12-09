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
void err_fun(double *nom_x, double *delta_x, double *out_7624822038084034798) {
   out_7624822038084034798[0] = delta_x[0] + nom_x[0];
   out_7624822038084034798[1] = delta_x[1] + nom_x[1];
   out_7624822038084034798[2] = delta_x[2] + nom_x[2];
   out_7624822038084034798[3] = delta_x[3] + nom_x[3];
   out_7624822038084034798[4] = delta_x[4] + nom_x[4];
   out_7624822038084034798[5] = delta_x[5] + nom_x[5];
   out_7624822038084034798[6] = delta_x[6] + nom_x[6];
   out_7624822038084034798[7] = delta_x[7] + nom_x[7];
   out_7624822038084034798[8] = delta_x[8] + nom_x[8];
   out_7624822038084034798[9] = delta_x[9] + nom_x[9];
   out_7624822038084034798[10] = delta_x[10] + nom_x[10];
   out_7624822038084034798[11] = delta_x[11] + nom_x[11];
   out_7624822038084034798[12] = delta_x[12] + nom_x[12];
   out_7624822038084034798[13] = delta_x[13] + nom_x[13];
   out_7624822038084034798[14] = delta_x[14] + nom_x[14];
   out_7624822038084034798[15] = delta_x[15] + nom_x[15];
   out_7624822038084034798[16] = delta_x[16] + nom_x[16];
   out_7624822038084034798[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5985639911375054812) {
   out_5985639911375054812[0] = -nom_x[0] + true_x[0];
   out_5985639911375054812[1] = -nom_x[1] + true_x[1];
   out_5985639911375054812[2] = -nom_x[2] + true_x[2];
   out_5985639911375054812[3] = -nom_x[3] + true_x[3];
   out_5985639911375054812[4] = -nom_x[4] + true_x[4];
   out_5985639911375054812[5] = -nom_x[5] + true_x[5];
   out_5985639911375054812[6] = -nom_x[6] + true_x[6];
   out_5985639911375054812[7] = -nom_x[7] + true_x[7];
   out_5985639911375054812[8] = -nom_x[8] + true_x[8];
   out_5985639911375054812[9] = -nom_x[9] + true_x[9];
   out_5985639911375054812[10] = -nom_x[10] + true_x[10];
   out_5985639911375054812[11] = -nom_x[11] + true_x[11];
   out_5985639911375054812[12] = -nom_x[12] + true_x[12];
   out_5985639911375054812[13] = -nom_x[13] + true_x[13];
   out_5985639911375054812[14] = -nom_x[14] + true_x[14];
   out_5985639911375054812[15] = -nom_x[15] + true_x[15];
   out_5985639911375054812[16] = -nom_x[16] + true_x[16];
   out_5985639911375054812[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_860068699055913589) {
   out_860068699055913589[0] = 1.0;
   out_860068699055913589[1] = 0.0;
   out_860068699055913589[2] = 0.0;
   out_860068699055913589[3] = 0.0;
   out_860068699055913589[4] = 0.0;
   out_860068699055913589[5] = 0.0;
   out_860068699055913589[6] = 0.0;
   out_860068699055913589[7] = 0.0;
   out_860068699055913589[8] = 0.0;
   out_860068699055913589[9] = 0.0;
   out_860068699055913589[10] = 0.0;
   out_860068699055913589[11] = 0.0;
   out_860068699055913589[12] = 0.0;
   out_860068699055913589[13] = 0.0;
   out_860068699055913589[14] = 0.0;
   out_860068699055913589[15] = 0.0;
   out_860068699055913589[16] = 0.0;
   out_860068699055913589[17] = 0.0;
   out_860068699055913589[18] = 0.0;
   out_860068699055913589[19] = 1.0;
   out_860068699055913589[20] = 0.0;
   out_860068699055913589[21] = 0.0;
   out_860068699055913589[22] = 0.0;
   out_860068699055913589[23] = 0.0;
   out_860068699055913589[24] = 0.0;
   out_860068699055913589[25] = 0.0;
   out_860068699055913589[26] = 0.0;
   out_860068699055913589[27] = 0.0;
   out_860068699055913589[28] = 0.0;
   out_860068699055913589[29] = 0.0;
   out_860068699055913589[30] = 0.0;
   out_860068699055913589[31] = 0.0;
   out_860068699055913589[32] = 0.0;
   out_860068699055913589[33] = 0.0;
   out_860068699055913589[34] = 0.0;
   out_860068699055913589[35] = 0.0;
   out_860068699055913589[36] = 0.0;
   out_860068699055913589[37] = 0.0;
   out_860068699055913589[38] = 1.0;
   out_860068699055913589[39] = 0.0;
   out_860068699055913589[40] = 0.0;
   out_860068699055913589[41] = 0.0;
   out_860068699055913589[42] = 0.0;
   out_860068699055913589[43] = 0.0;
   out_860068699055913589[44] = 0.0;
   out_860068699055913589[45] = 0.0;
   out_860068699055913589[46] = 0.0;
   out_860068699055913589[47] = 0.0;
   out_860068699055913589[48] = 0.0;
   out_860068699055913589[49] = 0.0;
   out_860068699055913589[50] = 0.0;
   out_860068699055913589[51] = 0.0;
   out_860068699055913589[52] = 0.0;
   out_860068699055913589[53] = 0.0;
   out_860068699055913589[54] = 0.0;
   out_860068699055913589[55] = 0.0;
   out_860068699055913589[56] = 0.0;
   out_860068699055913589[57] = 1.0;
   out_860068699055913589[58] = 0.0;
   out_860068699055913589[59] = 0.0;
   out_860068699055913589[60] = 0.0;
   out_860068699055913589[61] = 0.0;
   out_860068699055913589[62] = 0.0;
   out_860068699055913589[63] = 0.0;
   out_860068699055913589[64] = 0.0;
   out_860068699055913589[65] = 0.0;
   out_860068699055913589[66] = 0.0;
   out_860068699055913589[67] = 0.0;
   out_860068699055913589[68] = 0.0;
   out_860068699055913589[69] = 0.0;
   out_860068699055913589[70] = 0.0;
   out_860068699055913589[71] = 0.0;
   out_860068699055913589[72] = 0.0;
   out_860068699055913589[73] = 0.0;
   out_860068699055913589[74] = 0.0;
   out_860068699055913589[75] = 0.0;
   out_860068699055913589[76] = 1.0;
   out_860068699055913589[77] = 0.0;
   out_860068699055913589[78] = 0.0;
   out_860068699055913589[79] = 0.0;
   out_860068699055913589[80] = 0.0;
   out_860068699055913589[81] = 0.0;
   out_860068699055913589[82] = 0.0;
   out_860068699055913589[83] = 0.0;
   out_860068699055913589[84] = 0.0;
   out_860068699055913589[85] = 0.0;
   out_860068699055913589[86] = 0.0;
   out_860068699055913589[87] = 0.0;
   out_860068699055913589[88] = 0.0;
   out_860068699055913589[89] = 0.0;
   out_860068699055913589[90] = 0.0;
   out_860068699055913589[91] = 0.0;
   out_860068699055913589[92] = 0.0;
   out_860068699055913589[93] = 0.0;
   out_860068699055913589[94] = 0.0;
   out_860068699055913589[95] = 1.0;
   out_860068699055913589[96] = 0.0;
   out_860068699055913589[97] = 0.0;
   out_860068699055913589[98] = 0.0;
   out_860068699055913589[99] = 0.0;
   out_860068699055913589[100] = 0.0;
   out_860068699055913589[101] = 0.0;
   out_860068699055913589[102] = 0.0;
   out_860068699055913589[103] = 0.0;
   out_860068699055913589[104] = 0.0;
   out_860068699055913589[105] = 0.0;
   out_860068699055913589[106] = 0.0;
   out_860068699055913589[107] = 0.0;
   out_860068699055913589[108] = 0.0;
   out_860068699055913589[109] = 0.0;
   out_860068699055913589[110] = 0.0;
   out_860068699055913589[111] = 0.0;
   out_860068699055913589[112] = 0.0;
   out_860068699055913589[113] = 0.0;
   out_860068699055913589[114] = 1.0;
   out_860068699055913589[115] = 0.0;
   out_860068699055913589[116] = 0.0;
   out_860068699055913589[117] = 0.0;
   out_860068699055913589[118] = 0.0;
   out_860068699055913589[119] = 0.0;
   out_860068699055913589[120] = 0.0;
   out_860068699055913589[121] = 0.0;
   out_860068699055913589[122] = 0.0;
   out_860068699055913589[123] = 0.0;
   out_860068699055913589[124] = 0.0;
   out_860068699055913589[125] = 0.0;
   out_860068699055913589[126] = 0.0;
   out_860068699055913589[127] = 0.0;
   out_860068699055913589[128] = 0.0;
   out_860068699055913589[129] = 0.0;
   out_860068699055913589[130] = 0.0;
   out_860068699055913589[131] = 0.0;
   out_860068699055913589[132] = 0.0;
   out_860068699055913589[133] = 1.0;
   out_860068699055913589[134] = 0.0;
   out_860068699055913589[135] = 0.0;
   out_860068699055913589[136] = 0.0;
   out_860068699055913589[137] = 0.0;
   out_860068699055913589[138] = 0.0;
   out_860068699055913589[139] = 0.0;
   out_860068699055913589[140] = 0.0;
   out_860068699055913589[141] = 0.0;
   out_860068699055913589[142] = 0.0;
   out_860068699055913589[143] = 0.0;
   out_860068699055913589[144] = 0.0;
   out_860068699055913589[145] = 0.0;
   out_860068699055913589[146] = 0.0;
   out_860068699055913589[147] = 0.0;
   out_860068699055913589[148] = 0.0;
   out_860068699055913589[149] = 0.0;
   out_860068699055913589[150] = 0.0;
   out_860068699055913589[151] = 0.0;
   out_860068699055913589[152] = 1.0;
   out_860068699055913589[153] = 0.0;
   out_860068699055913589[154] = 0.0;
   out_860068699055913589[155] = 0.0;
   out_860068699055913589[156] = 0.0;
   out_860068699055913589[157] = 0.0;
   out_860068699055913589[158] = 0.0;
   out_860068699055913589[159] = 0.0;
   out_860068699055913589[160] = 0.0;
   out_860068699055913589[161] = 0.0;
   out_860068699055913589[162] = 0.0;
   out_860068699055913589[163] = 0.0;
   out_860068699055913589[164] = 0.0;
   out_860068699055913589[165] = 0.0;
   out_860068699055913589[166] = 0.0;
   out_860068699055913589[167] = 0.0;
   out_860068699055913589[168] = 0.0;
   out_860068699055913589[169] = 0.0;
   out_860068699055913589[170] = 0.0;
   out_860068699055913589[171] = 1.0;
   out_860068699055913589[172] = 0.0;
   out_860068699055913589[173] = 0.0;
   out_860068699055913589[174] = 0.0;
   out_860068699055913589[175] = 0.0;
   out_860068699055913589[176] = 0.0;
   out_860068699055913589[177] = 0.0;
   out_860068699055913589[178] = 0.0;
   out_860068699055913589[179] = 0.0;
   out_860068699055913589[180] = 0.0;
   out_860068699055913589[181] = 0.0;
   out_860068699055913589[182] = 0.0;
   out_860068699055913589[183] = 0.0;
   out_860068699055913589[184] = 0.0;
   out_860068699055913589[185] = 0.0;
   out_860068699055913589[186] = 0.0;
   out_860068699055913589[187] = 0.0;
   out_860068699055913589[188] = 0.0;
   out_860068699055913589[189] = 0.0;
   out_860068699055913589[190] = 1.0;
   out_860068699055913589[191] = 0.0;
   out_860068699055913589[192] = 0.0;
   out_860068699055913589[193] = 0.0;
   out_860068699055913589[194] = 0.0;
   out_860068699055913589[195] = 0.0;
   out_860068699055913589[196] = 0.0;
   out_860068699055913589[197] = 0.0;
   out_860068699055913589[198] = 0.0;
   out_860068699055913589[199] = 0.0;
   out_860068699055913589[200] = 0.0;
   out_860068699055913589[201] = 0.0;
   out_860068699055913589[202] = 0.0;
   out_860068699055913589[203] = 0.0;
   out_860068699055913589[204] = 0.0;
   out_860068699055913589[205] = 0.0;
   out_860068699055913589[206] = 0.0;
   out_860068699055913589[207] = 0.0;
   out_860068699055913589[208] = 0.0;
   out_860068699055913589[209] = 1.0;
   out_860068699055913589[210] = 0.0;
   out_860068699055913589[211] = 0.0;
   out_860068699055913589[212] = 0.0;
   out_860068699055913589[213] = 0.0;
   out_860068699055913589[214] = 0.0;
   out_860068699055913589[215] = 0.0;
   out_860068699055913589[216] = 0.0;
   out_860068699055913589[217] = 0.0;
   out_860068699055913589[218] = 0.0;
   out_860068699055913589[219] = 0.0;
   out_860068699055913589[220] = 0.0;
   out_860068699055913589[221] = 0.0;
   out_860068699055913589[222] = 0.0;
   out_860068699055913589[223] = 0.0;
   out_860068699055913589[224] = 0.0;
   out_860068699055913589[225] = 0.0;
   out_860068699055913589[226] = 0.0;
   out_860068699055913589[227] = 0.0;
   out_860068699055913589[228] = 1.0;
   out_860068699055913589[229] = 0.0;
   out_860068699055913589[230] = 0.0;
   out_860068699055913589[231] = 0.0;
   out_860068699055913589[232] = 0.0;
   out_860068699055913589[233] = 0.0;
   out_860068699055913589[234] = 0.0;
   out_860068699055913589[235] = 0.0;
   out_860068699055913589[236] = 0.0;
   out_860068699055913589[237] = 0.0;
   out_860068699055913589[238] = 0.0;
   out_860068699055913589[239] = 0.0;
   out_860068699055913589[240] = 0.0;
   out_860068699055913589[241] = 0.0;
   out_860068699055913589[242] = 0.0;
   out_860068699055913589[243] = 0.0;
   out_860068699055913589[244] = 0.0;
   out_860068699055913589[245] = 0.0;
   out_860068699055913589[246] = 0.0;
   out_860068699055913589[247] = 1.0;
   out_860068699055913589[248] = 0.0;
   out_860068699055913589[249] = 0.0;
   out_860068699055913589[250] = 0.0;
   out_860068699055913589[251] = 0.0;
   out_860068699055913589[252] = 0.0;
   out_860068699055913589[253] = 0.0;
   out_860068699055913589[254] = 0.0;
   out_860068699055913589[255] = 0.0;
   out_860068699055913589[256] = 0.0;
   out_860068699055913589[257] = 0.0;
   out_860068699055913589[258] = 0.0;
   out_860068699055913589[259] = 0.0;
   out_860068699055913589[260] = 0.0;
   out_860068699055913589[261] = 0.0;
   out_860068699055913589[262] = 0.0;
   out_860068699055913589[263] = 0.0;
   out_860068699055913589[264] = 0.0;
   out_860068699055913589[265] = 0.0;
   out_860068699055913589[266] = 1.0;
   out_860068699055913589[267] = 0.0;
   out_860068699055913589[268] = 0.0;
   out_860068699055913589[269] = 0.0;
   out_860068699055913589[270] = 0.0;
   out_860068699055913589[271] = 0.0;
   out_860068699055913589[272] = 0.0;
   out_860068699055913589[273] = 0.0;
   out_860068699055913589[274] = 0.0;
   out_860068699055913589[275] = 0.0;
   out_860068699055913589[276] = 0.0;
   out_860068699055913589[277] = 0.0;
   out_860068699055913589[278] = 0.0;
   out_860068699055913589[279] = 0.0;
   out_860068699055913589[280] = 0.0;
   out_860068699055913589[281] = 0.0;
   out_860068699055913589[282] = 0.0;
   out_860068699055913589[283] = 0.0;
   out_860068699055913589[284] = 0.0;
   out_860068699055913589[285] = 1.0;
   out_860068699055913589[286] = 0.0;
   out_860068699055913589[287] = 0.0;
   out_860068699055913589[288] = 0.0;
   out_860068699055913589[289] = 0.0;
   out_860068699055913589[290] = 0.0;
   out_860068699055913589[291] = 0.0;
   out_860068699055913589[292] = 0.0;
   out_860068699055913589[293] = 0.0;
   out_860068699055913589[294] = 0.0;
   out_860068699055913589[295] = 0.0;
   out_860068699055913589[296] = 0.0;
   out_860068699055913589[297] = 0.0;
   out_860068699055913589[298] = 0.0;
   out_860068699055913589[299] = 0.0;
   out_860068699055913589[300] = 0.0;
   out_860068699055913589[301] = 0.0;
   out_860068699055913589[302] = 0.0;
   out_860068699055913589[303] = 0.0;
   out_860068699055913589[304] = 1.0;
   out_860068699055913589[305] = 0.0;
   out_860068699055913589[306] = 0.0;
   out_860068699055913589[307] = 0.0;
   out_860068699055913589[308] = 0.0;
   out_860068699055913589[309] = 0.0;
   out_860068699055913589[310] = 0.0;
   out_860068699055913589[311] = 0.0;
   out_860068699055913589[312] = 0.0;
   out_860068699055913589[313] = 0.0;
   out_860068699055913589[314] = 0.0;
   out_860068699055913589[315] = 0.0;
   out_860068699055913589[316] = 0.0;
   out_860068699055913589[317] = 0.0;
   out_860068699055913589[318] = 0.0;
   out_860068699055913589[319] = 0.0;
   out_860068699055913589[320] = 0.0;
   out_860068699055913589[321] = 0.0;
   out_860068699055913589[322] = 0.0;
   out_860068699055913589[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_561769750508393256) {
   out_561769750508393256[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_561769750508393256[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_561769750508393256[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_561769750508393256[3] = dt*state[12] + state[3];
   out_561769750508393256[4] = dt*state[13] + state[4];
   out_561769750508393256[5] = dt*state[14] + state[5];
   out_561769750508393256[6] = state[6];
   out_561769750508393256[7] = state[7];
   out_561769750508393256[8] = state[8];
   out_561769750508393256[9] = state[9];
   out_561769750508393256[10] = state[10];
   out_561769750508393256[11] = state[11];
   out_561769750508393256[12] = state[12];
   out_561769750508393256[13] = state[13];
   out_561769750508393256[14] = state[14];
   out_561769750508393256[15] = state[15];
   out_561769750508393256[16] = state[16];
   out_561769750508393256[17] = state[17];
}
void F_fun(double *state, double dt, double *out_7774999600540689907) {
   out_7774999600540689907[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7774999600540689907[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7774999600540689907[2] = 0;
   out_7774999600540689907[3] = 0;
   out_7774999600540689907[4] = 0;
   out_7774999600540689907[5] = 0;
   out_7774999600540689907[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7774999600540689907[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7774999600540689907[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_7774999600540689907[9] = 0;
   out_7774999600540689907[10] = 0;
   out_7774999600540689907[11] = 0;
   out_7774999600540689907[12] = 0;
   out_7774999600540689907[13] = 0;
   out_7774999600540689907[14] = 0;
   out_7774999600540689907[15] = 0;
   out_7774999600540689907[16] = 0;
   out_7774999600540689907[17] = 0;
   out_7774999600540689907[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7774999600540689907[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7774999600540689907[20] = 0;
   out_7774999600540689907[21] = 0;
   out_7774999600540689907[22] = 0;
   out_7774999600540689907[23] = 0;
   out_7774999600540689907[24] = 0;
   out_7774999600540689907[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7774999600540689907[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_7774999600540689907[27] = 0;
   out_7774999600540689907[28] = 0;
   out_7774999600540689907[29] = 0;
   out_7774999600540689907[30] = 0;
   out_7774999600540689907[31] = 0;
   out_7774999600540689907[32] = 0;
   out_7774999600540689907[33] = 0;
   out_7774999600540689907[34] = 0;
   out_7774999600540689907[35] = 0;
   out_7774999600540689907[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7774999600540689907[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7774999600540689907[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7774999600540689907[39] = 0;
   out_7774999600540689907[40] = 0;
   out_7774999600540689907[41] = 0;
   out_7774999600540689907[42] = 0;
   out_7774999600540689907[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7774999600540689907[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_7774999600540689907[45] = 0;
   out_7774999600540689907[46] = 0;
   out_7774999600540689907[47] = 0;
   out_7774999600540689907[48] = 0;
   out_7774999600540689907[49] = 0;
   out_7774999600540689907[50] = 0;
   out_7774999600540689907[51] = 0;
   out_7774999600540689907[52] = 0;
   out_7774999600540689907[53] = 0;
   out_7774999600540689907[54] = 0;
   out_7774999600540689907[55] = 0;
   out_7774999600540689907[56] = 0;
   out_7774999600540689907[57] = 1;
   out_7774999600540689907[58] = 0;
   out_7774999600540689907[59] = 0;
   out_7774999600540689907[60] = 0;
   out_7774999600540689907[61] = 0;
   out_7774999600540689907[62] = 0;
   out_7774999600540689907[63] = 0;
   out_7774999600540689907[64] = 0;
   out_7774999600540689907[65] = 0;
   out_7774999600540689907[66] = dt;
   out_7774999600540689907[67] = 0;
   out_7774999600540689907[68] = 0;
   out_7774999600540689907[69] = 0;
   out_7774999600540689907[70] = 0;
   out_7774999600540689907[71] = 0;
   out_7774999600540689907[72] = 0;
   out_7774999600540689907[73] = 0;
   out_7774999600540689907[74] = 0;
   out_7774999600540689907[75] = 0;
   out_7774999600540689907[76] = 1;
   out_7774999600540689907[77] = 0;
   out_7774999600540689907[78] = 0;
   out_7774999600540689907[79] = 0;
   out_7774999600540689907[80] = 0;
   out_7774999600540689907[81] = 0;
   out_7774999600540689907[82] = 0;
   out_7774999600540689907[83] = 0;
   out_7774999600540689907[84] = 0;
   out_7774999600540689907[85] = dt;
   out_7774999600540689907[86] = 0;
   out_7774999600540689907[87] = 0;
   out_7774999600540689907[88] = 0;
   out_7774999600540689907[89] = 0;
   out_7774999600540689907[90] = 0;
   out_7774999600540689907[91] = 0;
   out_7774999600540689907[92] = 0;
   out_7774999600540689907[93] = 0;
   out_7774999600540689907[94] = 0;
   out_7774999600540689907[95] = 1;
   out_7774999600540689907[96] = 0;
   out_7774999600540689907[97] = 0;
   out_7774999600540689907[98] = 0;
   out_7774999600540689907[99] = 0;
   out_7774999600540689907[100] = 0;
   out_7774999600540689907[101] = 0;
   out_7774999600540689907[102] = 0;
   out_7774999600540689907[103] = 0;
   out_7774999600540689907[104] = dt;
   out_7774999600540689907[105] = 0;
   out_7774999600540689907[106] = 0;
   out_7774999600540689907[107] = 0;
   out_7774999600540689907[108] = 0;
   out_7774999600540689907[109] = 0;
   out_7774999600540689907[110] = 0;
   out_7774999600540689907[111] = 0;
   out_7774999600540689907[112] = 0;
   out_7774999600540689907[113] = 0;
   out_7774999600540689907[114] = 1;
   out_7774999600540689907[115] = 0;
   out_7774999600540689907[116] = 0;
   out_7774999600540689907[117] = 0;
   out_7774999600540689907[118] = 0;
   out_7774999600540689907[119] = 0;
   out_7774999600540689907[120] = 0;
   out_7774999600540689907[121] = 0;
   out_7774999600540689907[122] = 0;
   out_7774999600540689907[123] = 0;
   out_7774999600540689907[124] = 0;
   out_7774999600540689907[125] = 0;
   out_7774999600540689907[126] = 0;
   out_7774999600540689907[127] = 0;
   out_7774999600540689907[128] = 0;
   out_7774999600540689907[129] = 0;
   out_7774999600540689907[130] = 0;
   out_7774999600540689907[131] = 0;
   out_7774999600540689907[132] = 0;
   out_7774999600540689907[133] = 1;
   out_7774999600540689907[134] = 0;
   out_7774999600540689907[135] = 0;
   out_7774999600540689907[136] = 0;
   out_7774999600540689907[137] = 0;
   out_7774999600540689907[138] = 0;
   out_7774999600540689907[139] = 0;
   out_7774999600540689907[140] = 0;
   out_7774999600540689907[141] = 0;
   out_7774999600540689907[142] = 0;
   out_7774999600540689907[143] = 0;
   out_7774999600540689907[144] = 0;
   out_7774999600540689907[145] = 0;
   out_7774999600540689907[146] = 0;
   out_7774999600540689907[147] = 0;
   out_7774999600540689907[148] = 0;
   out_7774999600540689907[149] = 0;
   out_7774999600540689907[150] = 0;
   out_7774999600540689907[151] = 0;
   out_7774999600540689907[152] = 1;
   out_7774999600540689907[153] = 0;
   out_7774999600540689907[154] = 0;
   out_7774999600540689907[155] = 0;
   out_7774999600540689907[156] = 0;
   out_7774999600540689907[157] = 0;
   out_7774999600540689907[158] = 0;
   out_7774999600540689907[159] = 0;
   out_7774999600540689907[160] = 0;
   out_7774999600540689907[161] = 0;
   out_7774999600540689907[162] = 0;
   out_7774999600540689907[163] = 0;
   out_7774999600540689907[164] = 0;
   out_7774999600540689907[165] = 0;
   out_7774999600540689907[166] = 0;
   out_7774999600540689907[167] = 0;
   out_7774999600540689907[168] = 0;
   out_7774999600540689907[169] = 0;
   out_7774999600540689907[170] = 0;
   out_7774999600540689907[171] = 1;
   out_7774999600540689907[172] = 0;
   out_7774999600540689907[173] = 0;
   out_7774999600540689907[174] = 0;
   out_7774999600540689907[175] = 0;
   out_7774999600540689907[176] = 0;
   out_7774999600540689907[177] = 0;
   out_7774999600540689907[178] = 0;
   out_7774999600540689907[179] = 0;
   out_7774999600540689907[180] = 0;
   out_7774999600540689907[181] = 0;
   out_7774999600540689907[182] = 0;
   out_7774999600540689907[183] = 0;
   out_7774999600540689907[184] = 0;
   out_7774999600540689907[185] = 0;
   out_7774999600540689907[186] = 0;
   out_7774999600540689907[187] = 0;
   out_7774999600540689907[188] = 0;
   out_7774999600540689907[189] = 0;
   out_7774999600540689907[190] = 1;
   out_7774999600540689907[191] = 0;
   out_7774999600540689907[192] = 0;
   out_7774999600540689907[193] = 0;
   out_7774999600540689907[194] = 0;
   out_7774999600540689907[195] = 0;
   out_7774999600540689907[196] = 0;
   out_7774999600540689907[197] = 0;
   out_7774999600540689907[198] = 0;
   out_7774999600540689907[199] = 0;
   out_7774999600540689907[200] = 0;
   out_7774999600540689907[201] = 0;
   out_7774999600540689907[202] = 0;
   out_7774999600540689907[203] = 0;
   out_7774999600540689907[204] = 0;
   out_7774999600540689907[205] = 0;
   out_7774999600540689907[206] = 0;
   out_7774999600540689907[207] = 0;
   out_7774999600540689907[208] = 0;
   out_7774999600540689907[209] = 1;
   out_7774999600540689907[210] = 0;
   out_7774999600540689907[211] = 0;
   out_7774999600540689907[212] = 0;
   out_7774999600540689907[213] = 0;
   out_7774999600540689907[214] = 0;
   out_7774999600540689907[215] = 0;
   out_7774999600540689907[216] = 0;
   out_7774999600540689907[217] = 0;
   out_7774999600540689907[218] = 0;
   out_7774999600540689907[219] = 0;
   out_7774999600540689907[220] = 0;
   out_7774999600540689907[221] = 0;
   out_7774999600540689907[222] = 0;
   out_7774999600540689907[223] = 0;
   out_7774999600540689907[224] = 0;
   out_7774999600540689907[225] = 0;
   out_7774999600540689907[226] = 0;
   out_7774999600540689907[227] = 0;
   out_7774999600540689907[228] = 1;
   out_7774999600540689907[229] = 0;
   out_7774999600540689907[230] = 0;
   out_7774999600540689907[231] = 0;
   out_7774999600540689907[232] = 0;
   out_7774999600540689907[233] = 0;
   out_7774999600540689907[234] = 0;
   out_7774999600540689907[235] = 0;
   out_7774999600540689907[236] = 0;
   out_7774999600540689907[237] = 0;
   out_7774999600540689907[238] = 0;
   out_7774999600540689907[239] = 0;
   out_7774999600540689907[240] = 0;
   out_7774999600540689907[241] = 0;
   out_7774999600540689907[242] = 0;
   out_7774999600540689907[243] = 0;
   out_7774999600540689907[244] = 0;
   out_7774999600540689907[245] = 0;
   out_7774999600540689907[246] = 0;
   out_7774999600540689907[247] = 1;
   out_7774999600540689907[248] = 0;
   out_7774999600540689907[249] = 0;
   out_7774999600540689907[250] = 0;
   out_7774999600540689907[251] = 0;
   out_7774999600540689907[252] = 0;
   out_7774999600540689907[253] = 0;
   out_7774999600540689907[254] = 0;
   out_7774999600540689907[255] = 0;
   out_7774999600540689907[256] = 0;
   out_7774999600540689907[257] = 0;
   out_7774999600540689907[258] = 0;
   out_7774999600540689907[259] = 0;
   out_7774999600540689907[260] = 0;
   out_7774999600540689907[261] = 0;
   out_7774999600540689907[262] = 0;
   out_7774999600540689907[263] = 0;
   out_7774999600540689907[264] = 0;
   out_7774999600540689907[265] = 0;
   out_7774999600540689907[266] = 1;
   out_7774999600540689907[267] = 0;
   out_7774999600540689907[268] = 0;
   out_7774999600540689907[269] = 0;
   out_7774999600540689907[270] = 0;
   out_7774999600540689907[271] = 0;
   out_7774999600540689907[272] = 0;
   out_7774999600540689907[273] = 0;
   out_7774999600540689907[274] = 0;
   out_7774999600540689907[275] = 0;
   out_7774999600540689907[276] = 0;
   out_7774999600540689907[277] = 0;
   out_7774999600540689907[278] = 0;
   out_7774999600540689907[279] = 0;
   out_7774999600540689907[280] = 0;
   out_7774999600540689907[281] = 0;
   out_7774999600540689907[282] = 0;
   out_7774999600540689907[283] = 0;
   out_7774999600540689907[284] = 0;
   out_7774999600540689907[285] = 1;
   out_7774999600540689907[286] = 0;
   out_7774999600540689907[287] = 0;
   out_7774999600540689907[288] = 0;
   out_7774999600540689907[289] = 0;
   out_7774999600540689907[290] = 0;
   out_7774999600540689907[291] = 0;
   out_7774999600540689907[292] = 0;
   out_7774999600540689907[293] = 0;
   out_7774999600540689907[294] = 0;
   out_7774999600540689907[295] = 0;
   out_7774999600540689907[296] = 0;
   out_7774999600540689907[297] = 0;
   out_7774999600540689907[298] = 0;
   out_7774999600540689907[299] = 0;
   out_7774999600540689907[300] = 0;
   out_7774999600540689907[301] = 0;
   out_7774999600540689907[302] = 0;
   out_7774999600540689907[303] = 0;
   out_7774999600540689907[304] = 1;
   out_7774999600540689907[305] = 0;
   out_7774999600540689907[306] = 0;
   out_7774999600540689907[307] = 0;
   out_7774999600540689907[308] = 0;
   out_7774999600540689907[309] = 0;
   out_7774999600540689907[310] = 0;
   out_7774999600540689907[311] = 0;
   out_7774999600540689907[312] = 0;
   out_7774999600540689907[313] = 0;
   out_7774999600540689907[314] = 0;
   out_7774999600540689907[315] = 0;
   out_7774999600540689907[316] = 0;
   out_7774999600540689907[317] = 0;
   out_7774999600540689907[318] = 0;
   out_7774999600540689907[319] = 0;
   out_7774999600540689907[320] = 0;
   out_7774999600540689907[321] = 0;
   out_7774999600540689907[322] = 0;
   out_7774999600540689907[323] = 1;
}
void h_4(double *state, double *unused, double *out_4533027644783735660) {
   out_4533027644783735660[0] = state[6] + state[9];
   out_4533027644783735660[1] = state[7] + state[10];
   out_4533027644783735660[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_337878782826984515) {
   out_337878782826984515[0] = 0;
   out_337878782826984515[1] = 0;
   out_337878782826984515[2] = 0;
   out_337878782826984515[3] = 0;
   out_337878782826984515[4] = 0;
   out_337878782826984515[5] = 0;
   out_337878782826984515[6] = 1;
   out_337878782826984515[7] = 0;
   out_337878782826984515[8] = 0;
   out_337878782826984515[9] = 1;
   out_337878782826984515[10] = 0;
   out_337878782826984515[11] = 0;
   out_337878782826984515[12] = 0;
   out_337878782826984515[13] = 0;
   out_337878782826984515[14] = 0;
   out_337878782826984515[15] = 0;
   out_337878782826984515[16] = 0;
   out_337878782826984515[17] = 0;
   out_337878782826984515[18] = 0;
   out_337878782826984515[19] = 0;
   out_337878782826984515[20] = 0;
   out_337878782826984515[21] = 0;
   out_337878782826984515[22] = 0;
   out_337878782826984515[23] = 0;
   out_337878782826984515[24] = 0;
   out_337878782826984515[25] = 1;
   out_337878782826984515[26] = 0;
   out_337878782826984515[27] = 0;
   out_337878782826984515[28] = 1;
   out_337878782826984515[29] = 0;
   out_337878782826984515[30] = 0;
   out_337878782826984515[31] = 0;
   out_337878782826984515[32] = 0;
   out_337878782826984515[33] = 0;
   out_337878782826984515[34] = 0;
   out_337878782826984515[35] = 0;
   out_337878782826984515[36] = 0;
   out_337878782826984515[37] = 0;
   out_337878782826984515[38] = 0;
   out_337878782826984515[39] = 0;
   out_337878782826984515[40] = 0;
   out_337878782826984515[41] = 0;
   out_337878782826984515[42] = 0;
   out_337878782826984515[43] = 0;
   out_337878782826984515[44] = 1;
   out_337878782826984515[45] = 0;
   out_337878782826984515[46] = 0;
   out_337878782826984515[47] = 1;
   out_337878782826984515[48] = 0;
   out_337878782826984515[49] = 0;
   out_337878782826984515[50] = 0;
   out_337878782826984515[51] = 0;
   out_337878782826984515[52] = 0;
   out_337878782826984515[53] = 0;
}
void h_10(double *state, double *unused, double *out_3622225068472495028) {
   out_3622225068472495028[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3622225068472495028[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3622225068472495028[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_5784156697281938217) {
   out_5784156697281938217[0] = 0;
   out_5784156697281938217[1] = 9.8100000000000005*cos(state[1]);
   out_5784156697281938217[2] = 0;
   out_5784156697281938217[3] = 0;
   out_5784156697281938217[4] = -state[8];
   out_5784156697281938217[5] = state[7];
   out_5784156697281938217[6] = 0;
   out_5784156697281938217[7] = state[5];
   out_5784156697281938217[8] = -state[4];
   out_5784156697281938217[9] = 0;
   out_5784156697281938217[10] = 0;
   out_5784156697281938217[11] = 0;
   out_5784156697281938217[12] = 1;
   out_5784156697281938217[13] = 0;
   out_5784156697281938217[14] = 0;
   out_5784156697281938217[15] = 1;
   out_5784156697281938217[16] = 0;
   out_5784156697281938217[17] = 0;
   out_5784156697281938217[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_5784156697281938217[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_5784156697281938217[20] = 0;
   out_5784156697281938217[21] = state[8];
   out_5784156697281938217[22] = 0;
   out_5784156697281938217[23] = -state[6];
   out_5784156697281938217[24] = -state[5];
   out_5784156697281938217[25] = 0;
   out_5784156697281938217[26] = state[3];
   out_5784156697281938217[27] = 0;
   out_5784156697281938217[28] = 0;
   out_5784156697281938217[29] = 0;
   out_5784156697281938217[30] = 0;
   out_5784156697281938217[31] = 1;
   out_5784156697281938217[32] = 0;
   out_5784156697281938217[33] = 0;
   out_5784156697281938217[34] = 1;
   out_5784156697281938217[35] = 0;
   out_5784156697281938217[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_5784156697281938217[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_5784156697281938217[38] = 0;
   out_5784156697281938217[39] = -state[7];
   out_5784156697281938217[40] = state[6];
   out_5784156697281938217[41] = 0;
   out_5784156697281938217[42] = state[4];
   out_5784156697281938217[43] = -state[3];
   out_5784156697281938217[44] = 0;
   out_5784156697281938217[45] = 0;
   out_5784156697281938217[46] = 0;
   out_5784156697281938217[47] = 0;
   out_5784156697281938217[48] = 0;
   out_5784156697281938217[49] = 0;
   out_5784156697281938217[50] = 1;
   out_5784156697281938217[51] = 0;
   out_5784156697281938217[52] = 0;
   out_5784156697281938217[53] = 1;
}
void h_13(double *state, double *unused, double *out_4755347386611362170) {
   out_4755347386611362170[0] = state[3];
   out_4755347386611362170[1] = state[4];
   out_4755347386611362170[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3495876680475539509) {
   out_3495876680475539509[0] = 0;
   out_3495876680475539509[1] = 0;
   out_3495876680475539509[2] = 0;
   out_3495876680475539509[3] = 1;
   out_3495876680475539509[4] = 0;
   out_3495876680475539509[5] = 0;
   out_3495876680475539509[6] = 0;
   out_3495876680475539509[7] = 0;
   out_3495876680475539509[8] = 0;
   out_3495876680475539509[9] = 0;
   out_3495876680475539509[10] = 0;
   out_3495876680475539509[11] = 0;
   out_3495876680475539509[12] = 0;
   out_3495876680475539509[13] = 0;
   out_3495876680475539509[14] = 0;
   out_3495876680475539509[15] = 0;
   out_3495876680475539509[16] = 0;
   out_3495876680475539509[17] = 0;
   out_3495876680475539509[18] = 0;
   out_3495876680475539509[19] = 0;
   out_3495876680475539509[20] = 0;
   out_3495876680475539509[21] = 0;
   out_3495876680475539509[22] = 1;
   out_3495876680475539509[23] = 0;
   out_3495876680475539509[24] = 0;
   out_3495876680475539509[25] = 0;
   out_3495876680475539509[26] = 0;
   out_3495876680475539509[27] = 0;
   out_3495876680475539509[28] = 0;
   out_3495876680475539509[29] = 0;
   out_3495876680475539509[30] = 0;
   out_3495876680475539509[31] = 0;
   out_3495876680475539509[32] = 0;
   out_3495876680475539509[33] = 0;
   out_3495876680475539509[34] = 0;
   out_3495876680475539509[35] = 0;
   out_3495876680475539509[36] = 0;
   out_3495876680475539509[37] = 0;
   out_3495876680475539509[38] = 0;
   out_3495876680475539509[39] = 0;
   out_3495876680475539509[40] = 0;
   out_3495876680475539509[41] = 1;
   out_3495876680475539509[42] = 0;
   out_3495876680475539509[43] = 0;
   out_3495876680475539509[44] = 0;
   out_3495876680475539509[45] = 0;
   out_3495876680475539509[46] = 0;
   out_3495876680475539509[47] = 0;
   out_3495876680475539509[48] = 0;
   out_3495876680475539509[49] = 0;
   out_3495876680475539509[50] = 0;
   out_3495876680475539509[51] = 0;
   out_3495876680475539509[52] = 0;
   out_3495876680475539509[53] = 0;
}
void h_14(double *state, double *unused, double *out_7642432050011915478) {
   out_7642432050011915478[0] = state[6];
   out_7642432050011915478[1] = state[7];
   out_7642432050011915478[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2744909649468387781) {
   out_2744909649468387781[0] = 0;
   out_2744909649468387781[1] = 0;
   out_2744909649468387781[2] = 0;
   out_2744909649468387781[3] = 0;
   out_2744909649468387781[4] = 0;
   out_2744909649468387781[5] = 0;
   out_2744909649468387781[6] = 1;
   out_2744909649468387781[7] = 0;
   out_2744909649468387781[8] = 0;
   out_2744909649468387781[9] = 0;
   out_2744909649468387781[10] = 0;
   out_2744909649468387781[11] = 0;
   out_2744909649468387781[12] = 0;
   out_2744909649468387781[13] = 0;
   out_2744909649468387781[14] = 0;
   out_2744909649468387781[15] = 0;
   out_2744909649468387781[16] = 0;
   out_2744909649468387781[17] = 0;
   out_2744909649468387781[18] = 0;
   out_2744909649468387781[19] = 0;
   out_2744909649468387781[20] = 0;
   out_2744909649468387781[21] = 0;
   out_2744909649468387781[22] = 0;
   out_2744909649468387781[23] = 0;
   out_2744909649468387781[24] = 0;
   out_2744909649468387781[25] = 1;
   out_2744909649468387781[26] = 0;
   out_2744909649468387781[27] = 0;
   out_2744909649468387781[28] = 0;
   out_2744909649468387781[29] = 0;
   out_2744909649468387781[30] = 0;
   out_2744909649468387781[31] = 0;
   out_2744909649468387781[32] = 0;
   out_2744909649468387781[33] = 0;
   out_2744909649468387781[34] = 0;
   out_2744909649468387781[35] = 0;
   out_2744909649468387781[36] = 0;
   out_2744909649468387781[37] = 0;
   out_2744909649468387781[38] = 0;
   out_2744909649468387781[39] = 0;
   out_2744909649468387781[40] = 0;
   out_2744909649468387781[41] = 0;
   out_2744909649468387781[42] = 0;
   out_2744909649468387781[43] = 0;
   out_2744909649468387781[44] = 1;
   out_2744909649468387781[45] = 0;
   out_2744909649468387781[46] = 0;
   out_2744909649468387781[47] = 0;
   out_2744909649468387781[48] = 0;
   out_2744909649468387781[49] = 0;
   out_2744909649468387781[50] = 0;
   out_2744909649468387781[51] = 0;
   out_2744909649468387781[52] = 0;
   out_2744909649468387781[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7624822038084034798) {
  err_fun(nom_x, delta_x, out_7624822038084034798);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5985639911375054812) {
  inv_err_fun(nom_x, true_x, out_5985639911375054812);
}
void pose_H_mod_fun(double *state, double *out_860068699055913589) {
  H_mod_fun(state, out_860068699055913589);
}
void pose_f_fun(double *state, double dt, double *out_561769750508393256) {
  f_fun(state,  dt, out_561769750508393256);
}
void pose_F_fun(double *state, double dt, double *out_7774999600540689907) {
  F_fun(state,  dt, out_7774999600540689907);
}
void pose_h_4(double *state, double *unused, double *out_4533027644783735660) {
  h_4(state, unused, out_4533027644783735660);
}
void pose_H_4(double *state, double *unused, double *out_337878782826984515) {
  H_4(state, unused, out_337878782826984515);
}
void pose_h_10(double *state, double *unused, double *out_3622225068472495028) {
  h_10(state, unused, out_3622225068472495028);
}
void pose_H_10(double *state, double *unused, double *out_5784156697281938217) {
  H_10(state, unused, out_5784156697281938217);
}
void pose_h_13(double *state, double *unused, double *out_4755347386611362170) {
  h_13(state, unused, out_4755347386611362170);
}
void pose_H_13(double *state, double *unused, double *out_3495876680475539509) {
  H_13(state, unused, out_3495876680475539509);
}
void pose_h_14(double *state, double *unused, double *out_7642432050011915478) {
  h_14(state, unused, out_7642432050011915478);
}
void pose_H_14(double *state, double *unused, double *out_2744909649468387781) {
  H_14(state, unused, out_2744909649468387781);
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
