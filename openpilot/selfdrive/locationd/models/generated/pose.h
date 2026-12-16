#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8471790710828161548);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7250334496104829026);
void pose_H_mod_fun(double *state, double *out_7324418550738419890);
void pose_f_fun(double *state, double dt, double *out_659431435586813424);
void pose_F_fun(double *state, double dt, double *out_7987813158640297602);
void pose_h_4(double *state, double *unused, double *out_6403283276434054548);
void pose_H_4(double *state, double *unused, double *out_2177963856913310384);
void pose_h_10(double *state, double *unused, double *out_1393547450671943209);
void pose_H_10(double *state, double *unused, double *out_5710717406554958455);
void pose_h_13(double *state, double *unused, double *out_7617010905681377377);
void pose_H_13(double *state, double *unused, double *out_5390237682245643185);
void pose_h_14(double *state, double *unused, double *out_8531549550667708130);
void pose_H_14(double *state, double *unused, double *out_904824575382061912);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}