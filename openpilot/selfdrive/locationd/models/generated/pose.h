#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_6479387920473982767);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7584786125141071754);
void pose_H_mod_fun(double *state, double *out_5916108479663083364);
void pose_f_fun(double *state, double dt, double *out_2670719572429826671);
void pose_F_fun(double *state, double dt, double *out_7039546338496109917);
void pose_h_4(double *state, double *unused, double *out_6238256682213134501);
void pose_H_4(double *state, double *unused, double *out_6670269481717795971);
void pose_h_10(double *state, double *unused, double *out_8554689296506248669);
void pose_H_10(double *state, double *unused, double *out_3899569686942810087);
void pose_h_13(double *state, double *unused, double *out_7470317044674482966);
void pose_H_13(double *state, double *unused, double *out_4165843383675054716);
void pose_h_14(double *state, double *unused, double *out_190541954867486421);
void pose_H_14(double *state, double *unused, double *out_7813233735652271116);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}