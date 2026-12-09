#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_3480279865384390424);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6564702867317685484);
void car_H_mod_fun(double *state, double *out_6475307971975313735);
void car_f_fun(double *state, double dt, double *out_1372529482597291037);
void car_F_fun(double *state, double dt, double *out_5315560708755709628);
void car_h_25(double *state, double *unused, double *out_2573071488154499171);
void car_H_25(double *state, double *unused, double *out_464420221716469673);
void car_h_24(double *state, double *unused, double *out_8754853872384134760);
void car_H_24(double *state, double *unused, double *out_2637069820721969239);
void car_h_30(double *state, double *unused, double *out_2415884819803370026);
void car_H_30(double *state, double *unused, double *out_4992116551844077871);
void car_h_26(double *state, double *unused, double *out_4538713385174686020);
void car_H_26(double *state, double *unused, double *out_4205923540590525897);
void car_h_27(double *state, double *unused, double *out_2389308509526794061);
void car_H_27(double *state, double *unused, double *out_2768522480660134654);
void car_h_29(double *state, double *unused, double *out_188520501005327625);
void car_H_29(double *state, double *unused, double *out_4481885207529685687);
void car_h_28(double *state, double *unused, double *out_1240447489458992748);
void car_H_28(double *state, double *unused, double *out_2518254935964359436);
void car_h_31(double *state, double *unused, double *out_9102837359204701509);
void car_H_31(double *state, double *unused, double *out_4832131642823877373);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}