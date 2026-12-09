#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7624822038084034798);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5985639911375054812);
void pose_H_mod_fun(double *state, double *out_860068699055913589);
void pose_f_fun(double *state, double dt, double *out_561769750508393256);
void pose_F_fun(double *state, double dt, double *out_7774999600540689907);
void pose_h_4(double *state, double *unused, double *out_4533027644783735660);
void pose_H_4(double *state, double *unused, double *out_337878782826984515);
void pose_h_10(double *state, double *unused, double *out_3622225068472495028);
void pose_H_10(double *state, double *unused, double *out_5784156697281938217);
void pose_h_13(double *state, double *unused, double *out_4755347386611362170);
void pose_H_13(double *state, double *unused, double *out_3495876680475539509);
void pose_h_14(double *state, double *unused, double *out_7642432050011915478);
void pose_H_14(double *state, double *unused, double *out_2744909649468387781);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}