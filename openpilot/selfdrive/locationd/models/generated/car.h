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
void car_err_fun(double *nom_x, double *delta_x, double *out_5073816902658930222);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7081146239046168869);
void car_H_mod_fun(double *state, double *out_5910021929802698737);
void car_f_fun(double *state, double dt, double *out_2700258126649316409);
void car_F_fun(double *state, double dt, double *out_2172009452140278089);
void car_h_25(double *state, double *unused, double *out_4677505987447226489);
void car_H_25(double *state, double *unused, double *out_2816003657010302229);
void car_h_24(double *state, double *unused, double *out_637087699787576887);
void car_H_24(double *state, double *unused, double *out_1402975408971893392);
void car_h_30(double *state, double *unused, double *out_3620589318552454584);
void car_H_30(double *state, double *unused, double *out_297670698503053602);
void car_h_26(double *state, double *unused, double *out_1772495644076649244);
void car_H_26(double *state, double *unused, double *out_6557506975884358453);
void car_h_27(double *state, double *unused, double *out_8203136902201815262);
void car_H_27(double *state, double *unused, double *out_1925923372680889615);
void car_h_29(double *state, double *unused, double *out_6606157643253714004);
void car_H_29(double *state, double *unused, double *out_212560645811338582);
void car_h_28(double *state, double *unused, double *out_202519917442411391);
void car_H_28(double *state, double *unused, double *out_4869838371258191992);
void car_h_31(double *state, double *unused, double *out_3083657799363541430);
void car_H_31(double *state, double *unused, double *out_2785357695133341801);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}