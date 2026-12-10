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
void car_err_fun(double *nom_x, double *delta_x, double *out_7506435054544185413);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6515286441636193282);
void car_H_mod_fun(double *state, double *out_2158155145317005819);
void car_f_fun(double *state, double dt, double *out_5924679862612235436);
void car_F_fun(double *state, double dt, double *out_3118461012320281696);
void car_h_25(double *state, double *unused, double *out_7194559814767440910);
void car_H_25(double *state, double *unused, double *out_1652820703116709107);
void car_h_24(double *state, double *unused, double *out_3881648507601836468);
void car_H_24(double *state, double *unused, double *out_7853853382967870533);
void car_h_30(double *state, double *unused, double *out_6919365752482935021);
void car_H_30(double *state, double *unused, double *out_1782159650259949177);
void car_h_26(double *state, double *unused, double *out_6525705053565770950);
void car_H_26(double *state, double *unused, double *out_5394324021990765331);
void car_h_27(double *state, double *unused, double *out_5490397762018614648);
void car_H_27(double *state, double *unused, double *out_3956922962060374088);
void car_h_29(double *state, double *unused, double *out_8111105031577546579);
void car_H_29(double *state, double *unused, double *out_1271928305945556993);
void car_h_28(double *state, double *unused, double *out_3305911702247382492);
void car_H_28(double *state, double *unused, double *out_691701965619769258);
void car_h_31(double *state, double *unused, double *out_4389701240765823068);
void car_H_31(double *state, double *unused, double *out_1622174741239748679);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}