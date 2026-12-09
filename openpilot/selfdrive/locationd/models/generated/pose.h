#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2190062198614897254);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3666733708981547213);
void pose_H_mod_fun(double *state, double *out_5588498242586901033);
void pose_f_fun(double *state, double dt, double *out_5963591322544439836);
void pose_F_fun(double *state, double dt, double *out_4216445941326980181);
void pose_h_4(double *state, double *unused, double *out_3737251711666685743);
void pose_H_4(double *state, double *unused, double *out_2513043596385511517);
void pose_h_10(double *state, double *unused, double *out_4235298866383641229);
void pose_H_10(double *state, double *unused, double *out_1231916949832137249);
void pose_h_13(double *state, double *unused, double *out_1352268286567099876);
void pose_H_13(double *state, double *unused, double *out_699230228946821284);
void pose_h_14(double *state, double *unused, double *out_425266302924166352);
void pose_H_14(double *state, double *unused, double *out_1450197259953973012);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}