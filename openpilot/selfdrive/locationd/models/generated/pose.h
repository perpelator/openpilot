#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3110110397444316056);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7562200131514181649);
void pose_H_mod_fun(double *state, double *out_1769822006271652963);
void pose_f_fun(double *state, double dt, double *out_3682245794892299571);
void pose_F_fun(double *state, double dt, double *out_6416188569796928462);
void pose_h_4(double *state, double *unused, double *out_3946175393179573379);
void pose_H_4(double *state, double *unused, double *out_8555909754417031390);
void pose_h_10(double *state, double *unused, double *out_5944902558118720750);
void pose_H_10(double *state, double *unused, double *out_8520225216204946224);
void pose_h_13(double *state, double *unused, double *out_7589097687401936246);
void pose_H_13(double *state, double *unused, double *out_7991307834735187286);
void pose_h_14(double *state, double *unused, double *out_8590165393869089493);
void pose_H_14(double *state, double *unused, double *out_6808045886997147930);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}