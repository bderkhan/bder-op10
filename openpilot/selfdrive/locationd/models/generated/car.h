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
void car_err_fun(double *nom_x, double *delta_x, double *out_4867337519673757835);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_464476129947988790);
void car_H_mod_fun(double *state, double *out_9085365605289676930);
void car_f_fun(double *state, double dt, double *out_7920989967605023537);
void car_F_fun(double *state, double dt, double *out_6560672986191555727);
void car_h_25(double *state, double *unused, double *out_4004481071609494580);
void car_H_25(double *state, double *unused, double *out_4457686643235209846);
void car_h_24(double *state, double *unused, double *out_7496203840439102708);
void car_H_24(double *state, double *unused, double *out_4854331947589069341);
void car_h_30(double *state, double *unused, double *out_4859630353283526606);
void car_H_30(double *state, double *unused, double *out_1939353684727961219);
void car_h_26(double *state, double *unused, double *out_1219123115459977288);
void car_H_26(double *state, double *unused, double *out_8199189962109266070);
void car_h_27(double *state, double *unused, double *out_9006154339270340225);
void car_H_27(double *state, double *unused, double *out_4114116996528386130);
void car_h_29(double *state, double *unused, double *out_8848967670919211080);
void car_H_29(double *state, double *unused, double *out_1429122340413569035);
void car_h_28(double *state, double *unused, double *out_5969368287826007540);
void car_H_28(double *state, double *unused, double *out_6511521357483099609);
void car_h_31(double *state, double *unused, double *out_2583346854866800583);
void car_H_31(double *state, double *unused, double *out_8825398064342617546);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}