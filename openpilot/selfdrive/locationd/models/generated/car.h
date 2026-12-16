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
void car_err_fun(double *nom_x, double *delta_x, double *out_4827124723367940553);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_901014648386417805);
void car_H_mod_fun(double *state, double *out_136613581125360808);
void car_f_fun(double *state, double dt, double *out_7905621574410232386);
void car_F_fun(double *state, double dt, double *out_1398449695317536635);
void car_h_25(double *state, double *unused, double *out_6823080615060647479);
void car_H_25(double *state, double *unused, double *out_4931444424053229917);
void car_h_24(double *state, double *unused, double *out_313943013051515693);
void car_H_24(double *state, double *unused, double *out_7104094023058729483);
void car_h_30(double *state, double *unused, double *out_7986213930394881787);
void car_H_30(double *state, double *unused, double *out_2413111465545981290);
void car_h_26(double *state, double *unused, double *out_5458856875653824184);
void car_H_26(double *state, double *unused, double *out_1626918454292429316);
void car_h_27(double *state, double *unused, double *out_6557245939930561414);
void car_H_27(double *state, double *unused, double *out_4587874777346406201);
void car_h_29(double *state, double *unused, double *out_8929723783296544222);
void car_H_29(double *state, double *unused, double *out_1902880121231589106);
void car_h_28(double *state, double *unused, double *out_1555572672269715769);
void car_H_28(double *state, double *unused, double *out_6985279138301119680);
void car_h_31(double *state, double *unused, double *out_8338456258747027724);
void car_H_31(double *state, double *unused, double *out_2253126556525780792);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}