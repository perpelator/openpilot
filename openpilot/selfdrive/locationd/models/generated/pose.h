#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_344473380740746178);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4108434708579598581);
void pose_H_mod_fun(double *state, double *out_4164102191359862340);
void pose_f_fun(double *state, double dt, double *out_4564284934677531182);
void pose_F_fun(double *state, double dt, double *out_3815959544036495862);
void pose_h_4(double *state, double *unused, double *out_5176619770189279098);
void pose_H_4(double *state, double *unused, double *out_7506947024006674743);
void pose_h_10(double *state, double *unused, double *out_3938417234778753534);
void pose_H_10(double *state, double *unused, double *out_6648858649680822648);
void pose_h_13(double *state, double *unused, double *out_4815677438676061855);
void pose_H_13(double *state, double *unused, double *out_3673191560704150719);
void pose_h_14(double *state, double *unused, double *out_3587551776209664356);
void pose_H_14(double *state, double *unused, double *out_4424158591711302447);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}