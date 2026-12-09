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
void car_err_fun(double *nom_x, double *delta_x, double *out_1385370342002959862);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6104404587126741529);
void car_H_mod_fun(double *state, double *out_4531178265422347103);
void car_f_fun(double *state, double dt, double *out_794723326694031505);
void car_F_fun(double *state, double dt, double *out_5986356489587005117);
void car_h_25(double *state, double *unused, double *out_4450620414927422533);
void car_H_25(double *state, double *unused, double *out_5406487009761350083);
void car_h_24(double *state, double *unused, double *out_1135950171312409590);
void car_H_24(double *state, double *unused, double *out_3233837410755850517);
void car_h_30(double *state, double *unused, double *out_6601023971862915022);
void car_H_30(double *state, double *unused, double *out_7924819968268598710);
void car_h_26(double *state, double *unused, double *out_8808934050402303909);
void car_H_26(double *state, double *unused, double *out_8711012979522150684);
void car_h_27(double *state, double *unused, double *out_1795830642532750935);
void car_H_27(double *state, double *unused, double *out_5750056656468173799);
void car_h_29(double *state, double *unused, double *out_4412736329161924764);
void car_H_29(double *state, double *unused, double *out_8435051312582990894);
void car_h_28(double *state, double *unused, double *out_7933076511308108355);
void car_H_28(double *state, double *unused, double *out_3352652295513460320);
void car_h_31(double *state, double *unused, double *out_2320214811422928403);
void car_H_31(double *state, double *unused, double *out_8084804877288799208);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}