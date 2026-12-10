#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7748311896847792196);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3544918059250942067);
void pose_H_mod_fun(double *state, double *out_27121622400136154);
void pose_f_fun(double *state, double dt, double *out_3780155137929925819);
void pose_F_fun(double *state, double dt, double *out_5174982001685976133);
void pose_h_4(double *state, double *unused, double *out_6534905107321677045);
void pose_H_4(double *state, double *unused, double *out_8985862797513548338);
void pose_h_10(double *state, double *unused, double *out_5548124179011747315);
void pose_H_10(double *state, double *unused, double *out_2839323059004698048);
void pose_h_13(double *state, double *unused, double *out_4665303683853957329);
void pose_H_13(double *state, double *unused, double *out_6248607450863670477);
void pose_h_14(double *state, double *unused, double *out_611956413152521919);
void pose_H_14(double *state, double *unused, double *out_5497640419856518749);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}