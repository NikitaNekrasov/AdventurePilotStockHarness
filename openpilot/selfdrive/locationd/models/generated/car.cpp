#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_3480279865384390424) {
   out_3480279865384390424[0] = delta_x[0] + nom_x[0];
   out_3480279865384390424[1] = delta_x[1] + nom_x[1];
   out_3480279865384390424[2] = delta_x[2] + nom_x[2];
   out_3480279865384390424[3] = delta_x[3] + nom_x[3];
   out_3480279865384390424[4] = delta_x[4] + nom_x[4];
   out_3480279865384390424[5] = delta_x[5] + nom_x[5];
   out_3480279865384390424[6] = delta_x[6] + nom_x[6];
   out_3480279865384390424[7] = delta_x[7] + nom_x[7];
   out_3480279865384390424[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6564702867317685484) {
   out_6564702867317685484[0] = -nom_x[0] + true_x[0];
   out_6564702867317685484[1] = -nom_x[1] + true_x[1];
   out_6564702867317685484[2] = -nom_x[2] + true_x[2];
   out_6564702867317685484[3] = -nom_x[3] + true_x[3];
   out_6564702867317685484[4] = -nom_x[4] + true_x[4];
   out_6564702867317685484[5] = -nom_x[5] + true_x[5];
   out_6564702867317685484[6] = -nom_x[6] + true_x[6];
   out_6564702867317685484[7] = -nom_x[7] + true_x[7];
   out_6564702867317685484[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6475307971975313735) {
   out_6475307971975313735[0] = 1.0;
   out_6475307971975313735[1] = 0.0;
   out_6475307971975313735[2] = 0.0;
   out_6475307971975313735[3] = 0.0;
   out_6475307971975313735[4] = 0.0;
   out_6475307971975313735[5] = 0.0;
   out_6475307971975313735[6] = 0.0;
   out_6475307971975313735[7] = 0.0;
   out_6475307971975313735[8] = 0.0;
   out_6475307971975313735[9] = 0.0;
   out_6475307971975313735[10] = 1.0;
   out_6475307971975313735[11] = 0.0;
   out_6475307971975313735[12] = 0.0;
   out_6475307971975313735[13] = 0.0;
   out_6475307971975313735[14] = 0.0;
   out_6475307971975313735[15] = 0.0;
   out_6475307971975313735[16] = 0.0;
   out_6475307971975313735[17] = 0.0;
   out_6475307971975313735[18] = 0.0;
   out_6475307971975313735[19] = 0.0;
   out_6475307971975313735[20] = 1.0;
   out_6475307971975313735[21] = 0.0;
   out_6475307971975313735[22] = 0.0;
   out_6475307971975313735[23] = 0.0;
   out_6475307971975313735[24] = 0.0;
   out_6475307971975313735[25] = 0.0;
   out_6475307971975313735[26] = 0.0;
   out_6475307971975313735[27] = 0.0;
   out_6475307971975313735[28] = 0.0;
   out_6475307971975313735[29] = 0.0;
   out_6475307971975313735[30] = 1.0;
   out_6475307971975313735[31] = 0.0;
   out_6475307971975313735[32] = 0.0;
   out_6475307971975313735[33] = 0.0;
   out_6475307971975313735[34] = 0.0;
   out_6475307971975313735[35] = 0.0;
   out_6475307971975313735[36] = 0.0;
   out_6475307971975313735[37] = 0.0;
   out_6475307971975313735[38] = 0.0;
   out_6475307971975313735[39] = 0.0;
   out_6475307971975313735[40] = 1.0;
   out_6475307971975313735[41] = 0.0;
   out_6475307971975313735[42] = 0.0;
   out_6475307971975313735[43] = 0.0;
   out_6475307971975313735[44] = 0.0;
   out_6475307971975313735[45] = 0.0;
   out_6475307971975313735[46] = 0.0;
   out_6475307971975313735[47] = 0.0;
   out_6475307971975313735[48] = 0.0;
   out_6475307971975313735[49] = 0.0;
   out_6475307971975313735[50] = 1.0;
   out_6475307971975313735[51] = 0.0;
   out_6475307971975313735[52] = 0.0;
   out_6475307971975313735[53] = 0.0;
   out_6475307971975313735[54] = 0.0;
   out_6475307971975313735[55] = 0.0;
   out_6475307971975313735[56] = 0.0;
   out_6475307971975313735[57] = 0.0;
   out_6475307971975313735[58] = 0.0;
   out_6475307971975313735[59] = 0.0;
   out_6475307971975313735[60] = 1.0;
   out_6475307971975313735[61] = 0.0;
   out_6475307971975313735[62] = 0.0;
   out_6475307971975313735[63] = 0.0;
   out_6475307971975313735[64] = 0.0;
   out_6475307971975313735[65] = 0.0;
   out_6475307971975313735[66] = 0.0;
   out_6475307971975313735[67] = 0.0;
   out_6475307971975313735[68] = 0.0;
   out_6475307971975313735[69] = 0.0;
   out_6475307971975313735[70] = 1.0;
   out_6475307971975313735[71] = 0.0;
   out_6475307971975313735[72] = 0.0;
   out_6475307971975313735[73] = 0.0;
   out_6475307971975313735[74] = 0.0;
   out_6475307971975313735[75] = 0.0;
   out_6475307971975313735[76] = 0.0;
   out_6475307971975313735[77] = 0.0;
   out_6475307971975313735[78] = 0.0;
   out_6475307971975313735[79] = 0.0;
   out_6475307971975313735[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_1372529482597291037) {
   out_1372529482597291037[0] = state[0];
   out_1372529482597291037[1] = state[1];
   out_1372529482597291037[2] = state[2];
   out_1372529482597291037[3] = state[3];
   out_1372529482597291037[4] = state[4];
   out_1372529482597291037[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_1372529482597291037[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_1372529482597291037[7] = state[7];
   out_1372529482597291037[8] = state[8];
}
void F_fun(double *state, double dt, double *out_5315560708755709628) {
   out_5315560708755709628[0] = 1;
   out_5315560708755709628[1] = 0;
   out_5315560708755709628[2] = 0;
   out_5315560708755709628[3] = 0;
   out_5315560708755709628[4] = 0;
   out_5315560708755709628[5] = 0;
   out_5315560708755709628[6] = 0;
   out_5315560708755709628[7] = 0;
   out_5315560708755709628[8] = 0;
   out_5315560708755709628[9] = 0;
   out_5315560708755709628[10] = 1;
   out_5315560708755709628[11] = 0;
   out_5315560708755709628[12] = 0;
   out_5315560708755709628[13] = 0;
   out_5315560708755709628[14] = 0;
   out_5315560708755709628[15] = 0;
   out_5315560708755709628[16] = 0;
   out_5315560708755709628[17] = 0;
   out_5315560708755709628[18] = 0;
   out_5315560708755709628[19] = 0;
   out_5315560708755709628[20] = 1;
   out_5315560708755709628[21] = 0;
   out_5315560708755709628[22] = 0;
   out_5315560708755709628[23] = 0;
   out_5315560708755709628[24] = 0;
   out_5315560708755709628[25] = 0;
   out_5315560708755709628[26] = 0;
   out_5315560708755709628[27] = 0;
   out_5315560708755709628[28] = 0;
   out_5315560708755709628[29] = 0;
   out_5315560708755709628[30] = 1;
   out_5315560708755709628[31] = 0;
   out_5315560708755709628[32] = 0;
   out_5315560708755709628[33] = 0;
   out_5315560708755709628[34] = 0;
   out_5315560708755709628[35] = 0;
   out_5315560708755709628[36] = 0;
   out_5315560708755709628[37] = 0;
   out_5315560708755709628[38] = 0;
   out_5315560708755709628[39] = 0;
   out_5315560708755709628[40] = 1;
   out_5315560708755709628[41] = 0;
   out_5315560708755709628[42] = 0;
   out_5315560708755709628[43] = 0;
   out_5315560708755709628[44] = 0;
   out_5315560708755709628[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_5315560708755709628[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_5315560708755709628[47] = -dt*stiffness_front*state[0]/state[1];
   out_5315560708755709628[48] = -dt*stiffness_front*state[0]/state[1];
   out_5315560708755709628[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_5315560708755709628[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_5315560708755709628[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_5315560708755709628[52] = dt*stiffness_front*state[0]/state[1];
   out_5315560708755709628[53] = -9.8100000000000005*dt;
   out_5315560708755709628[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_5315560708755709628[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_5315560708755709628[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5315560708755709628[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5315560708755709628[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_5315560708755709628[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_5315560708755709628[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_5315560708755709628[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5315560708755709628[62] = 0;
   out_5315560708755709628[63] = 0;
   out_5315560708755709628[64] = 0;
   out_5315560708755709628[65] = 0;
   out_5315560708755709628[66] = 0;
   out_5315560708755709628[67] = 0;
   out_5315560708755709628[68] = 0;
   out_5315560708755709628[69] = 0;
   out_5315560708755709628[70] = 1;
   out_5315560708755709628[71] = 0;
   out_5315560708755709628[72] = 0;
   out_5315560708755709628[73] = 0;
   out_5315560708755709628[74] = 0;
   out_5315560708755709628[75] = 0;
   out_5315560708755709628[76] = 0;
   out_5315560708755709628[77] = 0;
   out_5315560708755709628[78] = 0;
   out_5315560708755709628[79] = 0;
   out_5315560708755709628[80] = 1;
}
void h_25(double *state, double *unused, double *out_2573071488154499171) {
   out_2573071488154499171[0] = state[6];
}
void H_25(double *state, double *unused, double *out_464420221716469673) {
   out_464420221716469673[0] = 0;
   out_464420221716469673[1] = 0;
   out_464420221716469673[2] = 0;
   out_464420221716469673[3] = 0;
   out_464420221716469673[4] = 0;
   out_464420221716469673[5] = 0;
   out_464420221716469673[6] = 1;
   out_464420221716469673[7] = 0;
   out_464420221716469673[8] = 0;
}
void h_24(double *state, double *unused, double *out_8754853872384134760) {
   out_8754853872384134760[0] = state[4];
   out_8754853872384134760[1] = state[5];
}
void H_24(double *state, double *unused, double *out_2637069820721969239) {
   out_2637069820721969239[0] = 0;
   out_2637069820721969239[1] = 0;
   out_2637069820721969239[2] = 0;
   out_2637069820721969239[3] = 0;
   out_2637069820721969239[4] = 1;
   out_2637069820721969239[5] = 0;
   out_2637069820721969239[6] = 0;
   out_2637069820721969239[7] = 0;
   out_2637069820721969239[8] = 0;
   out_2637069820721969239[9] = 0;
   out_2637069820721969239[10] = 0;
   out_2637069820721969239[11] = 0;
   out_2637069820721969239[12] = 0;
   out_2637069820721969239[13] = 0;
   out_2637069820721969239[14] = 1;
   out_2637069820721969239[15] = 0;
   out_2637069820721969239[16] = 0;
   out_2637069820721969239[17] = 0;
}
void h_30(double *state, double *unused, double *out_2415884819803370026) {
   out_2415884819803370026[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4992116551844077871) {
   out_4992116551844077871[0] = 0;
   out_4992116551844077871[1] = 0;
   out_4992116551844077871[2] = 0;
   out_4992116551844077871[3] = 0;
   out_4992116551844077871[4] = 1;
   out_4992116551844077871[5] = 0;
   out_4992116551844077871[6] = 0;
   out_4992116551844077871[7] = 0;
   out_4992116551844077871[8] = 0;
}
void h_26(double *state, double *unused, double *out_4538713385174686020) {
   out_4538713385174686020[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4205923540590525897) {
   out_4205923540590525897[0] = 0;
   out_4205923540590525897[1] = 0;
   out_4205923540590525897[2] = 0;
   out_4205923540590525897[3] = 0;
   out_4205923540590525897[4] = 0;
   out_4205923540590525897[5] = 0;
   out_4205923540590525897[6] = 0;
   out_4205923540590525897[7] = 1;
   out_4205923540590525897[8] = 0;
}
void h_27(double *state, double *unused, double *out_2389308509526794061) {
   out_2389308509526794061[0] = state[3];
}
void H_27(double *state, double *unused, double *out_2768522480660134654) {
   out_2768522480660134654[0] = 0;
   out_2768522480660134654[1] = 0;
   out_2768522480660134654[2] = 0;
   out_2768522480660134654[3] = 1;
   out_2768522480660134654[4] = 0;
   out_2768522480660134654[5] = 0;
   out_2768522480660134654[6] = 0;
   out_2768522480660134654[7] = 0;
   out_2768522480660134654[8] = 0;
}
void h_29(double *state, double *unused, double *out_188520501005327625) {
   out_188520501005327625[0] = state[1];
}
void H_29(double *state, double *unused, double *out_4481885207529685687) {
   out_4481885207529685687[0] = 0;
   out_4481885207529685687[1] = 1;
   out_4481885207529685687[2] = 0;
   out_4481885207529685687[3] = 0;
   out_4481885207529685687[4] = 0;
   out_4481885207529685687[5] = 0;
   out_4481885207529685687[6] = 0;
   out_4481885207529685687[7] = 0;
   out_4481885207529685687[8] = 0;
}
void h_28(double *state, double *unused, double *out_1240447489458992748) {
   out_1240447489458992748[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2518254935964359436) {
   out_2518254935964359436[0] = 1;
   out_2518254935964359436[1] = 0;
   out_2518254935964359436[2] = 0;
   out_2518254935964359436[3] = 0;
   out_2518254935964359436[4] = 0;
   out_2518254935964359436[5] = 0;
   out_2518254935964359436[6] = 0;
   out_2518254935964359436[7] = 0;
   out_2518254935964359436[8] = 0;
}
void h_31(double *state, double *unused, double *out_9102837359204701509) {
   out_9102837359204701509[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4832131642823877373) {
   out_4832131642823877373[0] = 0;
   out_4832131642823877373[1] = 0;
   out_4832131642823877373[2] = 0;
   out_4832131642823877373[3] = 0;
   out_4832131642823877373[4] = 0;
   out_4832131642823877373[5] = 0;
   out_4832131642823877373[6] = 0;
   out_4832131642823877373[7] = 0;
   out_4832131642823877373[8] = 1;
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

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_3480279865384390424) {
  err_fun(nom_x, delta_x, out_3480279865384390424);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6564702867317685484) {
  inv_err_fun(nom_x, true_x, out_6564702867317685484);
}
void car_H_mod_fun(double *state, double *out_6475307971975313735) {
  H_mod_fun(state, out_6475307971975313735);
}
void car_f_fun(double *state, double dt, double *out_1372529482597291037) {
  f_fun(state,  dt, out_1372529482597291037);
}
void car_F_fun(double *state, double dt, double *out_5315560708755709628) {
  F_fun(state,  dt, out_5315560708755709628);
}
void car_h_25(double *state, double *unused, double *out_2573071488154499171) {
  h_25(state, unused, out_2573071488154499171);
}
void car_H_25(double *state, double *unused, double *out_464420221716469673) {
  H_25(state, unused, out_464420221716469673);
}
void car_h_24(double *state, double *unused, double *out_8754853872384134760) {
  h_24(state, unused, out_8754853872384134760);
}
void car_H_24(double *state, double *unused, double *out_2637069820721969239) {
  H_24(state, unused, out_2637069820721969239);
}
void car_h_30(double *state, double *unused, double *out_2415884819803370026) {
  h_30(state, unused, out_2415884819803370026);
}
void car_H_30(double *state, double *unused, double *out_4992116551844077871) {
  H_30(state, unused, out_4992116551844077871);
}
void car_h_26(double *state, double *unused, double *out_4538713385174686020) {
  h_26(state, unused, out_4538713385174686020);
}
void car_H_26(double *state, double *unused, double *out_4205923540590525897) {
  H_26(state, unused, out_4205923540590525897);
}
void car_h_27(double *state, double *unused, double *out_2389308509526794061) {
  h_27(state, unused, out_2389308509526794061);
}
void car_H_27(double *state, double *unused, double *out_2768522480660134654) {
  H_27(state, unused, out_2768522480660134654);
}
void car_h_29(double *state, double *unused, double *out_188520501005327625) {
  h_29(state, unused, out_188520501005327625);
}
void car_H_29(double *state, double *unused, double *out_4481885207529685687) {
  H_29(state, unused, out_4481885207529685687);
}
void car_h_28(double *state, double *unused, double *out_1240447489458992748) {
  h_28(state, unused, out_1240447489458992748);
}
void car_H_28(double *state, double *unused, double *out_2518254935964359436) {
  H_28(state, unused, out_2518254935964359436);
}
void car_h_31(double *state, double *unused, double *out_9102837359204701509) {
  h_31(state, unused, out_9102837359204701509);
}
void car_H_31(double *state, double *unused, double *out_4832131642823877373) {
  H_31(state, unused, out_4832131642823877373);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
