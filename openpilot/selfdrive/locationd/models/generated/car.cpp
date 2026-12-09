#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double mass;

void set_mass(double x){ mass = x;}

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_1385370342002959862) {
   out_1385370342002959862[0] = delta_x[0] + nom_x[0];
   out_1385370342002959862[1] = delta_x[1] + nom_x[1];
   out_1385370342002959862[2] = delta_x[2] + nom_x[2];
   out_1385370342002959862[3] = delta_x[3] + nom_x[3];
   out_1385370342002959862[4] = delta_x[4] + nom_x[4];
   out_1385370342002959862[5] = delta_x[5] + nom_x[5];
   out_1385370342002959862[6] = delta_x[6] + nom_x[6];
   out_1385370342002959862[7] = delta_x[7] + nom_x[7];
   out_1385370342002959862[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6104404587126741529) {
   out_6104404587126741529[0] = -nom_x[0] + true_x[0];
   out_6104404587126741529[1] = -nom_x[1] + true_x[1];
   out_6104404587126741529[2] = -nom_x[2] + true_x[2];
   out_6104404587126741529[3] = -nom_x[3] + true_x[3];
   out_6104404587126741529[4] = -nom_x[4] + true_x[4];
   out_6104404587126741529[5] = -nom_x[5] + true_x[5];
   out_6104404587126741529[6] = -nom_x[6] + true_x[6];
   out_6104404587126741529[7] = -nom_x[7] + true_x[7];
   out_6104404587126741529[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4531178265422347103) {
   out_4531178265422347103[0] = 1.0;
   out_4531178265422347103[1] = 0.0;
   out_4531178265422347103[2] = 0.0;
   out_4531178265422347103[3] = 0.0;
   out_4531178265422347103[4] = 0.0;
   out_4531178265422347103[5] = 0.0;
   out_4531178265422347103[6] = 0.0;
   out_4531178265422347103[7] = 0.0;
   out_4531178265422347103[8] = 0.0;
   out_4531178265422347103[9] = 0.0;
   out_4531178265422347103[10] = 1.0;
   out_4531178265422347103[11] = 0.0;
   out_4531178265422347103[12] = 0.0;
   out_4531178265422347103[13] = 0.0;
   out_4531178265422347103[14] = 0.0;
   out_4531178265422347103[15] = 0.0;
   out_4531178265422347103[16] = 0.0;
   out_4531178265422347103[17] = 0.0;
   out_4531178265422347103[18] = 0.0;
   out_4531178265422347103[19] = 0.0;
   out_4531178265422347103[20] = 1.0;
   out_4531178265422347103[21] = 0.0;
   out_4531178265422347103[22] = 0.0;
   out_4531178265422347103[23] = 0.0;
   out_4531178265422347103[24] = 0.0;
   out_4531178265422347103[25] = 0.0;
   out_4531178265422347103[26] = 0.0;
   out_4531178265422347103[27] = 0.0;
   out_4531178265422347103[28] = 0.0;
   out_4531178265422347103[29] = 0.0;
   out_4531178265422347103[30] = 1.0;
   out_4531178265422347103[31] = 0.0;
   out_4531178265422347103[32] = 0.0;
   out_4531178265422347103[33] = 0.0;
   out_4531178265422347103[34] = 0.0;
   out_4531178265422347103[35] = 0.0;
   out_4531178265422347103[36] = 0.0;
   out_4531178265422347103[37] = 0.0;
   out_4531178265422347103[38] = 0.0;
   out_4531178265422347103[39] = 0.0;
   out_4531178265422347103[40] = 1.0;
   out_4531178265422347103[41] = 0.0;
   out_4531178265422347103[42] = 0.0;
   out_4531178265422347103[43] = 0.0;
   out_4531178265422347103[44] = 0.0;
   out_4531178265422347103[45] = 0.0;
   out_4531178265422347103[46] = 0.0;
   out_4531178265422347103[47] = 0.0;
   out_4531178265422347103[48] = 0.0;
   out_4531178265422347103[49] = 0.0;
   out_4531178265422347103[50] = 1.0;
   out_4531178265422347103[51] = 0.0;
   out_4531178265422347103[52] = 0.0;
   out_4531178265422347103[53] = 0.0;
   out_4531178265422347103[54] = 0.0;
   out_4531178265422347103[55] = 0.0;
   out_4531178265422347103[56] = 0.0;
   out_4531178265422347103[57] = 0.0;
   out_4531178265422347103[58] = 0.0;
   out_4531178265422347103[59] = 0.0;
   out_4531178265422347103[60] = 1.0;
   out_4531178265422347103[61] = 0.0;
   out_4531178265422347103[62] = 0.0;
   out_4531178265422347103[63] = 0.0;
   out_4531178265422347103[64] = 0.0;
   out_4531178265422347103[65] = 0.0;
   out_4531178265422347103[66] = 0.0;
   out_4531178265422347103[67] = 0.0;
   out_4531178265422347103[68] = 0.0;
   out_4531178265422347103[69] = 0.0;
   out_4531178265422347103[70] = 1.0;
   out_4531178265422347103[71] = 0.0;
   out_4531178265422347103[72] = 0.0;
   out_4531178265422347103[73] = 0.0;
   out_4531178265422347103[74] = 0.0;
   out_4531178265422347103[75] = 0.0;
   out_4531178265422347103[76] = 0.0;
   out_4531178265422347103[77] = 0.0;
   out_4531178265422347103[78] = 0.0;
   out_4531178265422347103[79] = 0.0;
   out_4531178265422347103[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_794723326694031505) {
   out_794723326694031505[0] = state[0];
   out_794723326694031505[1] = state[1];
   out_794723326694031505[2] = state[2];
   out_794723326694031505[3] = state[3];
   out_794723326694031505[4] = state[4];
   out_794723326694031505[5] = dt*((-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]))*state[6] - 9.8100000000000005*state[8] + stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*state[1]) + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*state[4])) + state[5];
   out_794723326694031505[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_794723326694031505[7] = state[7];
   out_794723326694031505[8] = state[8];
}
void F_fun(double *state, double dt, double *out_5986356489587005117) {
   out_5986356489587005117[0] = 1;
   out_5986356489587005117[1] = 0;
   out_5986356489587005117[2] = 0;
   out_5986356489587005117[3] = 0;
   out_5986356489587005117[4] = 0;
   out_5986356489587005117[5] = 0;
   out_5986356489587005117[6] = 0;
   out_5986356489587005117[7] = 0;
   out_5986356489587005117[8] = 0;
   out_5986356489587005117[9] = 0;
   out_5986356489587005117[10] = 1;
   out_5986356489587005117[11] = 0;
   out_5986356489587005117[12] = 0;
   out_5986356489587005117[13] = 0;
   out_5986356489587005117[14] = 0;
   out_5986356489587005117[15] = 0;
   out_5986356489587005117[16] = 0;
   out_5986356489587005117[17] = 0;
   out_5986356489587005117[18] = 0;
   out_5986356489587005117[19] = 0;
   out_5986356489587005117[20] = 1;
   out_5986356489587005117[21] = 0;
   out_5986356489587005117[22] = 0;
   out_5986356489587005117[23] = 0;
   out_5986356489587005117[24] = 0;
   out_5986356489587005117[25] = 0;
   out_5986356489587005117[26] = 0;
   out_5986356489587005117[27] = 0;
   out_5986356489587005117[28] = 0;
   out_5986356489587005117[29] = 0;
   out_5986356489587005117[30] = 1;
   out_5986356489587005117[31] = 0;
   out_5986356489587005117[32] = 0;
   out_5986356489587005117[33] = 0;
   out_5986356489587005117[34] = 0;
   out_5986356489587005117[35] = 0;
   out_5986356489587005117[36] = 0;
   out_5986356489587005117[37] = 0;
   out_5986356489587005117[38] = 0;
   out_5986356489587005117[39] = 0;
   out_5986356489587005117[40] = 1;
   out_5986356489587005117[41] = 0;
   out_5986356489587005117[42] = 0;
   out_5986356489587005117[43] = 0;
   out_5986356489587005117[44] = 0;
   out_5986356489587005117[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/(mass*state[1]) + (-stiffness_front - stiffness_rear)*state[5]/(mass*state[4]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/(mass*state[4]));
   out_5986356489587005117[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*pow(state[1], 2));
   out_5986356489587005117[47] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_5986356489587005117[48] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_5986356489587005117[49] = dt*((-1 - (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*pow(state[4], 2)))*state[6] - (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*pow(state[4], 2)));
   out_5986356489587005117[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/(mass*state[4]) + 1;
   out_5986356489587005117[51] = dt*(-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]));
   out_5986356489587005117[52] = dt*stiffness_front*state[0]/(mass*state[1]);
   out_5986356489587005117[53] = -9.8100000000000005*dt;
   out_5986356489587005117[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_5986356489587005117[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_5986356489587005117[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5986356489587005117[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5986356489587005117[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_5986356489587005117[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_5986356489587005117[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_5986356489587005117[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5986356489587005117[62] = 0;
   out_5986356489587005117[63] = 0;
   out_5986356489587005117[64] = 0;
   out_5986356489587005117[65] = 0;
   out_5986356489587005117[66] = 0;
   out_5986356489587005117[67] = 0;
   out_5986356489587005117[68] = 0;
   out_5986356489587005117[69] = 0;
   out_5986356489587005117[70] = 1;
   out_5986356489587005117[71] = 0;
   out_5986356489587005117[72] = 0;
   out_5986356489587005117[73] = 0;
   out_5986356489587005117[74] = 0;
   out_5986356489587005117[75] = 0;
   out_5986356489587005117[76] = 0;
   out_5986356489587005117[77] = 0;
   out_5986356489587005117[78] = 0;
   out_5986356489587005117[79] = 0;
   out_5986356489587005117[80] = 1;
}
void h_25(double *state, double *unused, double *out_4450620414927422533) {
   out_4450620414927422533[0] = state[6];
}
void H_25(double *state, double *unused, double *out_5406487009761350083) {
   out_5406487009761350083[0] = 0;
   out_5406487009761350083[1] = 0;
   out_5406487009761350083[2] = 0;
   out_5406487009761350083[3] = 0;
   out_5406487009761350083[4] = 0;
   out_5406487009761350083[5] = 0;
   out_5406487009761350083[6] = 1;
   out_5406487009761350083[7] = 0;
   out_5406487009761350083[8] = 0;
}
void h_24(double *state, double *unused, double *out_1135950171312409590) {
   out_1135950171312409590[0] = state[4];
   out_1135950171312409590[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3233837410755850517) {
   out_3233837410755850517[0] = 0;
   out_3233837410755850517[1] = 0;
   out_3233837410755850517[2] = 0;
   out_3233837410755850517[3] = 0;
   out_3233837410755850517[4] = 1;
   out_3233837410755850517[5] = 0;
   out_3233837410755850517[6] = 0;
   out_3233837410755850517[7] = 0;
   out_3233837410755850517[8] = 0;
   out_3233837410755850517[9] = 0;
   out_3233837410755850517[10] = 0;
   out_3233837410755850517[11] = 0;
   out_3233837410755850517[12] = 0;
   out_3233837410755850517[13] = 0;
   out_3233837410755850517[14] = 1;
   out_3233837410755850517[15] = 0;
   out_3233837410755850517[16] = 0;
   out_3233837410755850517[17] = 0;
}
void h_30(double *state, double *unused, double *out_6601023971862915022) {
   out_6601023971862915022[0] = state[4];
}
void H_30(double *state, double *unused, double *out_7924819968268598710) {
   out_7924819968268598710[0] = 0;
   out_7924819968268598710[1] = 0;
   out_7924819968268598710[2] = 0;
   out_7924819968268598710[3] = 0;
   out_7924819968268598710[4] = 1;
   out_7924819968268598710[5] = 0;
   out_7924819968268598710[6] = 0;
   out_7924819968268598710[7] = 0;
   out_7924819968268598710[8] = 0;
}
void h_26(double *state, double *unused, double *out_8808934050402303909) {
   out_8808934050402303909[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8711012979522150684) {
   out_8711012979522150684[0] = 0;
   out_8711012979522150684[1] = 0;
   out_8711012979522150684[2] = 0;
   out_8711012979522150684[3] = 0;
   out_8711012979522150684[4] = 0;
   out_8711012979522150684[5] = 0;
   out_8711012979522150684[6] = 0;
   out_8711012979522150684[7] = 1;
   out_8711012979522150684[8] = 0;
}
void h_27(double *state, double *unused, double *out_1795830642532750935) {
   out_1795830642532750935[0] = state[3];
}
void H_27(double *state, double *unused, double *out_5750056656468173799) {
   out_5750056656468173799[0] = 0;
   out_5750056656468173799[1] = 0;
   out_5750056656468173799[2] = 0;
   out_5750056656468173799[3] = 1;
   out_5750056656468173799[4] = 0;
   out_5750056656468173799[5] = 0;
   out_5750056656468173799[6] = 0;
   out_5750056656468173799[7] = 0;
   out_5750056656468173799[8] = 0;
}
void h_29(double *state, double *unused, double *out_4412736329161924764) {
   out_4412736329161924764[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8435051312582990894) {
   out_8435051312582990894[0] = 0;
   out_8435051312582990894[1] = 1;
   out_8435051312582990894[2] = 0;
   out_8435051312582990894[3] = 0;
   out_8435051312582990894[4] = 0;
   out_8435051312582990894[5] = 0;
   out_8435051312582990894[6] = 0;
   out_8435051312582990894[7] = 0;
   out_8435051312582990894[8] = 0;
}
void h_28(double *state, double *unused, double *out_7933076511308108355) {
   out_7933076511308108355[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3352652295513460320) {
   out_3352652295513460320[0] = 1;
   out_3352652295513460320[1] = 0;
   out_3352652295513460320[2] = 0;
   out_3352652295513460320[3] = 0;
   out_3352652295513460320[4] = 0;
   out_3352652295513460320[5] = 0;
   out_3352652295513460320[6] = 0;
   out_3352652295513460320[7] = 0;
   out_3352652295513460320[8] = 0;
}
void h_31(double *state, double *unused, double *out_2320214811422928403) {
   out_2320214811422928403[0] = state[8];
}
void H_31(double *state, double *unused, double *out_8084804877288799208) {
   out_8084804877288799208[0] = 0;
   out_8084804877288799208[1] = 0;
   out_8084804877288799208[2] = 0;
   out_8084804877288799208[3] = 0;
   out_8084804877288799208[4] = 0;
   out_8084804877288799208[5] = 0;
   out_8084804877288799208[6] = 0;
   out_8084804877288799208[7] = 0;
   out_8084804877288799208[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_1385370342002959862) {
  err_fun(nom_x, delta_x, out_1385370342002959862);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6104404587126741529) {
  inv_err_fun(nom_x, true_x, out_6104404587126741529);
}
void car_H_mod_fun(double *state, double *out_4531178265422347103) {
  H_mod_fun(state, out_4531178265422347103);
}
void car_f_fun(double *state, double dt, double *out_794723326694031505) {
  f_fun(state,  dt, out_794723326694031505);
}
void car_F_fun(double *state, double dt, double *out_5986356489587005117) {
  F_fun(state,  dt, out_5986356489587005117);
}
void car_h_25(double *state, double *unused, double *out_4450620414927422533) {
  h_25(state, unused, out_4450620414927422533);
}
void car_H_25(double *state, double *unused, double *out_5406487009761350083) {
  H_25(state, unused, out_5406487009761350083);
}
void car_h_24(double *state, double *unused, double *out_1135950171312409590) {
  h_24(state, unused, out_1135950171312409590);
}
void car_H_24(double *state, double *unused, double *out_3233837410755850517) {
  H_24(state, unused, out_3233837410755850517);
}
void car_h_30(double *state, double *unused, double *out_6601023971862915022) {
  h_30(state, unused, out_6601023971862915022);
}
void car_H_30(double *state, double *unused, double *out_7924819968268598710) {
  H_30(state, unused, out_7924819968268598710);
}
void car_h_26(double *state, double *unused, double *out_8808934050402303909) {
  h_26(state, unused, out_8808934050402303909);
}
void car_H_26(double *state, double *unused, double *out_8711012979522150684) {
  H_26(state, unused, out_8711012979522150684);
}
void car_h_27(double *state, double *unused, double *out_1795830642532750935) {
  h_27(state, unused, out_1795830642532750935);
}
void car_H_27(double *state, double *unused, double *out_5750056656468173799) {
  H_27(state, unused, out_5750056656468173799);
}
void car_h_29(double *state, double *unused, double *out_4412736329161924764) {
  h_29(state, unused, out_4412736329161924764);
}
void car_H_29(double *state, double *unused, double *out_8435051312582990894) {
  H_29(state, unused, out_8435051312582990894);
}
void car_h_28(double *state, double *unused, double *out_7933076511308108355) {
  h_28(state, unused, out_7933076511308108355);
}
void car_H_28(double *state, double *unused, double *out_3352652295513460320) {
  H_28(state, unused, out_3352652295513460320);
}
void car_h_31(double *state, double *unused, double *out_2320214811422928403) {
  h_31(state, unused, out_2320214811422928403);
}
void car_H_31(double *state, double *unused, double *out_8084804877288799208) {
  H_31(state, unused, out_8084804877288799208);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_mass(double x) {
  set_mass(x);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "mass", car_set_mass },
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
