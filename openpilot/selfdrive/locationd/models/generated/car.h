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
void car_err_fun(double *nom_x, double *delta_x, double *out_968922479033538864);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8816620891694346140);
void car_H_mod_fun(double *state, double *out_5312024178014091233);
void car_f_fun(double *state, double dt, double *out_2735326623307838994);
void car_F_fun(double *state, double dt, double *out_6833072577063198729);
void car_h_25(double *state, double *unused, double *out_1900062542505380311);
void car_H_25(double *state, double *unused, double *out_6187332922353094213);
void car_h_24(double *state, double *unused, double *out_6302400969482351970);
void car_H_24(double *state, double *unused, double *out_8701485552554134267);
void car_h_30(double *state, double *unused, double *out_5067252622175652183);
void car_H_30(double *state, double *unused, double *out_8705665880860342840);
void car_h_26(double *state, double *unused, double *out_65579354514806538);
void car_H_26(double *state, double *unused, double *out_8954885181595656802);
void car_h_27(double *state, double *unused, double *out_3101610725155465334);
void car_H_27(double *state, double *unused, double *out_6530902569059917929);
void car_h_29(double *state, double *unused, double *out_1650979332526582167);
void car_H_29(double *state, double *unused, double *out_9215897225174735024);
void car_h_28(double *state, double *unused, double *out_3154213996803581920);
void car_H_28(double *state, double *unused, double *out_4133498208105204450);
void car_h_31(double *state, double *unused, double *out_5761746018933881963);
void car_H_31(double *state, double *unused, double *out_8865650789880543338);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}