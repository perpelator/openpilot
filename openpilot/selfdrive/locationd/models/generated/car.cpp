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
void err_fun(double *nom_x, double *delta_x, double *out_4827124723367940553) {
   out_4827124723367940553[0] = delta_x[0] + nom_x[0];
   out_4827124723367940553[1] = delta_x[1] + nom_x[1];
   out_4827124723367940553[2] = delta_x[2] + nom_x[2];
   out_4827124723367940553[3] = delta_x[3] + nom_x[3];
   out_4827124723367940553[4] = delta_x[4] + nom_x[4];
   out_4827124723367940553[5] = delta_x[5] + nom_x[5];
   out_4827124723367940553[6] = delta_x[6] + nom_x[6];
   out_4827124723367940553[7] = delta_x[7] + nom_x[7];
   out_4827124723367940553[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_901014648386417805) {
   out_901014648386417805[0] = -nom_x[0] + true_x[0];
   out_901014648386417805[1] = -nom_x[1] + true_x[1];
   out_901014648386417805[2] = -nom_x[2] + true_x[2];
   out_901014648386417805[3] = -nom_x[3] + true_x[3];
   out_901014648386417805[4] = -nom_x[4] + true_x[4];
   out_901014648386417805[5] = -nom_x[5] + true_x[5];
   out_901014648386417805[6] = -nom_x[6] + true_x[6];
   out_901014648386417805[7] = -nom_x[7] + true_x[7];
   out_901014648386417805[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_136613581125360808) {
   out_136613581125360808[0] = 1.0;
   out_136613581125360808[1] = 0.0;
   out_136613581125360808[2] = 0.0;
   out_136613581125360808[3] = 0.0;
   out_136613581125360808[4] = 0.0;
   out_136613581125360808[5] = 0.0;
   out_136613581125360808[6] = 0.0;
   out_136613581125360808[7] = 0.0;
   out_136613581125360808[8] = 0.0;
   out_136613581125360808[9] = 0.0;
   out_136613581125360808[10] = 1.0;
   out_136613581125360808[11] = 0.0;
   out_136613581125360808[12] = 0.0;
   out_136613581125360808[13] = 0.0;
   out_136613581125360808[14] = 0.0;
   out_136613581125360808[15] = 0.0;
   out_136613581125360808[16] = 0.0;
   out_136613581125360808[17] = 0.0;
   out_136613581125360808[18] = 0.0;
   out_136613581125360808[19] = 0.0;
   out_136613581125360808[20] = 1.0;
   out_136613581125360808[21] = 0.0;
   out_136613581125360808[22] = 0.0;
   out_136613581125360808[23] = 0.0;
   out_136613581125360808[24] = 0.0;
   out_136613581125360808[25] = 0.0;
   out_136613581125360808[26] = 0.0;
   out_136613581125360808[27] = 0.0;
   out_136613581125360808[28] = 0.0;
   out_136613581125360808[29] = 0.0;
   out_136613581125360808[30] = 1.0;
   out_136613581125360808[31] = 0.0;
   out_136613581125360808[32] = 0.0;
   out_136613581125360808[33] = 0.0;
   out_136613581125360808[34] = 0.0;
   out_136613581125360808[35] = 0.0;
   out_136613581125360808[36] = 0.0;
   out_136613581125360808[37] = 0.0;
   out_136613581125360808[38] = 0.0;
   out_136613581125360808[39] = 0.0;
   out_136613581125360808[40] = 1.0;
   out_136613581125360808[41] = 0.0;
   out_136613581125360808[42] = 0.0;
   out_136613581125360808[43] = 0.0;
   out_136613581125360808[44] = 0.0;
   out_136613581125360808[45] = 0.0;
   out_136613581125360808[46] = 0.0;
   out_136613581125360808[47] = 0.0;
   out_136613581125360808[48] = 0.0;
   out_136613581125360808[49] = 0.0;
   out_136613581125360808[50] = 1.0;
   out_136613581125360808[51] = 0.0;
   out_136613581125360808[52] = 0.0;
   out_136613581125360808[53] = 0.0;
   out_136613581125360808[54] = 0.0;
   out_136613581125360808[55] = 0.0;
   out_136613581125360808[56] = 0.0;
   out_136613581125360808[57] = 0.0;
   out_136613581125360808[58] = 0.0;
   out_136613581125360808[59] = 0.0;
   out_136613581125360808[60] = 1.0;
   out_136613581125360808[61] = 0.0;
   out_136613581125360808[62] = 0.0;
   out_136613581125360808[63] = 0.0;
   out_136613581125360808[64] = 0.0;
   out_136613581125360808[65] = 0.0;
   out_136613581125360808[66] = 0.0;
   out_136613581125360808[67] = 0.0;
   out_136613581125360808[68] = 0.0;
   out_136613581125360808[69] = 0.0;
   out_136613581125360808[70] = 1.0;
   out_136613581125360808[71] = 0.0;
   out_136613581125360808[72] = 0.0;
   out_136613581125360808[73] = 0.0;
   out_136613581125360808[74] = 0.0;
   out_136613581125360808[75] = 0.0;
   out_136613581125360808[76] = 0.0;
   out_136613581125360808[77] = 0.0;
   out_136613581125360808[78] = 0.0;
   out_136613581125360808[79] = 0.0;
   out_136613581125360808[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_7905621574410232386) {
   out_7905621574410232386[0] = state[0];
   out_7905621574410232386[1] = state[1];
   out_7905621574410232386[2] = state[2];
   out_7905621574410232386[3] = state[3];
   out_7905621574410232386[4] = state[4];
   out_7905621574410232386[5] = dt*((-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]))*state[6] - 9.8100000000000005*state[8] + stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*state[1]) + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*state[4])) + state[5];
   out_7905621574410232386[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_7905621574410232386[7] = state[7];
   out_7905621574410232386[8] = state[8];
}
void F_fun(double *state, double dt, double *out_1398449695317536635) {
   out_1398449695317536635[0] = 1;
   out_1398449695317536635[1] = 0;
   out_1398449695317536635[2] = 0;
   out_1398449695317536635[3] = 0;
   out_1398449695317536635[4] = 0;
   out_1398449695317536635[5] = 0;
   out_1398449695317536635[6] = 0;
   out_1398449695317536635[7] = 0;
   out_1398449695317536635[8] = 0;
   out_1398449695317536635[9] = 0;
   out_1398449695317536635[10] = 1;
   out_1398449695317536635[11] = 0;
   out_1398449695317536635[12] = 0;
   out_1398449695317536635[13] = 0;
   out_1398449695317536635[14] = 0;
   out_1398449695317536635[15] = 0;
   out_1398449695317536635[16] = 0;
   out_1398449695317536635[17] = 0;
   out_1398449695317536635[18] = 0;
   out_1398449695317536635[19] = 0;
   out_1398449695317536635[20] = 1;
   out_1398449695317536635[21] = 0;
   out_1398449695317536635[22] = 0;
   out_1398449695317536635[23] = 0;
   out_1398449695317536635[24] = 0;
   out_1398449695317536635[25] = 0;
   out_1398449695317536635[26] = 0;
   out_1398449695317536635[27] = 0;
   out_1398449695317536635[28] = 0;
   out_1398449695317536635[29] = 0;
   out_1398449695317536635[30] = 1;
   out_1398449695317536635[31] = 0;
   out_1398449695317536635[32] = 0;
   out_1398449695317536635[33] = 0;
   out_1398449695317536635[34] = 0;
   out_1398449695317536635[35] = 0;
   out_1398449695317536635[36] = 0;
   out_1398449695317536635[37] = 0;
   out_1398449695317536635[38] = 0;
   out_1398449695317536635[39] = 0;
   out_1398449695317536635[40] = 1;
   out_1398449695317536635[41] = 0;
   out_1398449695317536635[42] = 0;
   out_1398449695317536635[43] = 0;
   out_1398449695317536635[44] = 0;
   out_1398449695317536635[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/(mass*state[1]) + (-stiffness_front - stiffness_rear)*state[5]/(mass*state[4]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/(mass*state[4]));
   out_1398449695317536635[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*pow(state[1], 2));
   out_1398449695317536635[47] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_1398449695317536635[48] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_1398449695317536635[49] = dt*((-1 - (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*pow(state[4], 2)))*state[6] - (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*pow(state[4], 2)));
   out_1398449695317536635[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/(mass*state[4]) + 1;
   out_1398449695317536635[51] = dt*(-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]));
   out_1398449695317536635[52] = dt*stiffness_front*state[0]/(mass*state[1]);
   out_1398449695317536635[53] = -9.8100000000000005*dt;
   out_1398449695317536635[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_1398449695317536635[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_1398449695317536635[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1398449695317536635[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1398449695317536635[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_1398449695317536635[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_1398449695317536635[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_1398449695317536635[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1398449695317536635[62] = 0;
   out_1398449695317536635[63] = 0;
   out_1398449695317536635[64] = 0;
   out_1398449695317536635[65] = 0;
   out_1398449695317536635[66] = 0;
   out_1398449695317536635[67] = 0;
   out_1398449695317536635[68] = 0;
   out_1398449695317536635[69] = 0;
   out_1398449695317536635[70] = 1;
   out_1398449695317536635[71] = 0;
   out_1398449695317536635[72] = 0;
   out_1398449695317536635[73] = 0;
   out_1398449695317536635[74] = 0;
   out_1398449695317536635[75] = 0;
   out_1398449695317536635[76] = 0;
   out_1398449695317536635[77] = 0;
   out_1398449695317536635[78] = 0;
   out_1398449695317536635[79] = 0;
   out_1398449695317536635[80] = 1;
}
void h_25(double *state, double *unused, double *out_6823080615060647479) {
   out_6823080615060647479[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4931444424053229917) {
   out_4931444424053229917[0] = 0;
   out_4931444424053229917[1] = 0;
   out_4931444424053229917[2] = 0;
   out_4931444424053229917[3] = 0;
   out_4931444424053229917[4] = 0;
   out_4931444424053229917[5] = 0;
   out_4931444424053229917[6] = 1;
   out_4931444424053229917[7] = 0;
   out_4931444424053229917[8] = 0;
}
void h_24(double *state, double *unused, double *out_313943013051515693) {
   out_313943013051515693[0] = state[4];
   out_313943013051515693[1] = state[5];
}
void H_24(double *state, double *unused, double *out_7104094023058729483) {
   out_7104094023058729483[0] = 0;
   out_7104094023058729483[1] = 0;
   out_7104094023058729483[2] = 0;
   out_7104094023058729483[3] = 0;
   out_7104094023058729483[4] = 1;
   out_7104094023058729483[5] = 0;
   out_7104094023058729483[6] = 0;
   out_7104094023058729483[7] = 0;
   out_7104094023058729483[8] = 0;
   out_7104094023058729483[9] = 0;
   out_7104094023058729483[10] = 0;
   out_7104094023058729483[11] = 0;
   out_7104094023058729483[12] = 0;
   out_7104094023058729483[13] = 0;
   out_7104094023058729483[14] = 1;
   out_7104094023058729483[15] = 0;
   out_7104094023058729483[16] = 0;
   out_7104094023058729483[17] = 0;
}
void h_30(double *state, double *unused, double *out_7986213930394881787) {
   out_7986213930394881787[0] = state[4];
}
void H_30(double *state, double *unused, double *out_2413111465545981290) {
   out_2413111465545981290[0] = 0;
   out_2413111465545981290[1] = 0;
   out_2413111465545981290[2] = 0;
   out_2413111465545981290[3] = 0;
   out_2413111465545981290[4] = 1;
   out_2413111465545981290[5] = 0;
   out_2413111465545981290[6] = 0;
   out_2413111465545981290[7] = 0;
   out_2413111465545981290[8] = 0;
}
void h_26(double *state, double *unused, double *out_5458856875653824184) {
   out_5458856875653824184[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1626918454292429316) {
   out_1626918454292429316[0] = 0;
   out_1626918454292429316[1] = 0;
   out_1626918454292429316[2] = 0;
   out_1626918454292429316[3] = 0;
   out_1626918454292429316[4] = 0;
   out_1626918454292429316[5] = 0;
   out_1626918454292429316[6] = 0;
   out_1626918454292429316[7] = 1;
   out_1626918454292429316[8] = 0;
}
void h_27(double *state, double *unused, double *out_6557245939930561414) {
   out_6557245939930561414[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4587874777346406201) {
   out_4587874777346406201[0] = 0;
   out_4587874777346406201[1] = 0;
   out_4587874777346406201[2] = 0;
   out_4587874777346406201[3] = 1;
   out_4587874777346406201[4] = 0;
   out_4587874777346406201[5] = 0;
   out_4587874777346406201[6] = 0;
   out_4587874777346406201[7] = 0;
   out_4587874777346406201[8] = 0;
}
void h_29(double *state, double *unused, double *out_8929723783296544222) {
   out_8929723783296544222[0] = state[1];
}
void H_29(double *state, double *unused, double *out_1902880121231589106) {
   out_1902880121231589106[0] = 0;
   out_1902880121231589106[1] = 1;
   out_1902880121231589106[2] = 0;
   out_1902880121231589106[3] = 0;
   out_1902880121231589106[4] = 0;
   out_1902880121231589106[5] = 0;
   out_1902880121231589106[6] = 0;
   out_1902880121231589106[7] = 0;
   out_1902880121231589106[8] = 0;
}
void h_28(double *state, double *unused, double *out_1555572672269715769) {
   out_1555572672269715769[0] = state[0];
}
void H_28(double *state, double *unused, double *out_6985279138301119680) {
   out_6985279138301119680[0] = 1;
   out_6985279138301119680[1] = 0;
   out_6985279138301119680[2] = 0;
   out_6985279138301119680[3] = 0;
   out_6985279138301119680[4] = 0;
   out_6985279138301119680[5] = 0;
   out_6985279138301119680[6] = 0;
   out_6985279138301119680[7] = 0;
   out_6985279138301119680[8] = 0;
}
void h_31(double *state, double *unused, double *out_8338456258747027724) {
   out_8338456258747027724[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2253126556525780792) {
   out_2253126556525780792[0] = 0;
   out_2253126556525780792[1] = 0;
   out_2253126556525780792[2] = 0;
   out_2253126556525780792[3] = 0;
   out_2253126556525780792[4] = 0;
   out_2253126556525780792[5] = 0;
   out_2253126556525780792[6] = 0;
   out_2253126556525780792[7] = 0;
   out_2253126556525780792[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4827124723367940553) {
  err_fun(nom_x, delta_x, out_4827124723367940553);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_901014648386417805) {
  inv_err_fun(nom_x, true_x, out_901014648386417805);
}
void car_H_mod_fun(double *state, double *out_136613581125360808) {
  H_mod_fun(state, out_136613581125360808);
}
void car_f_fun(double *state, double dt, double *out_7905621574410232386) {
  f_fun(state,  dt, out_7905621574410232386);
}
void car_F_fun(double *state, double dt, double *out_1398449695317536635) {
  F_fun(state,  dt, out_1398449695317536635);
}
void car_h_25(double *state, double *unused, double *out_6823080615060647479) {
  h_25(state, unused, out_6823080615060647479);
}
void car_H_25(double *state, double *unused, double *out_4931444424053229917) {
  H_25(state, unused, out_4931444424053229917);
}
void car_h_24(double *state, double *unused, double *out_313943013051515693) {
  h_24(state, unused, out_313943013051515693);
}
void car_H_24(double *state, double *unused, double *out_7104094023058729483) {
  H_24(state, unused, out_7104094023058729483);
}
void car_h_30(double *state, double *unused, double *out_7986213930394881787) {
  h_30(state, unused, out_7986213930394881787);
}
void car_H_30(double *state, double *unused, double *out_2413111465545981290) {
  H_30(state, unused, out_2413111465545981290);
}
void car_h_26(double *state, double *unused, double *out_5458856875653824184) {
  h_26(state, unused, out_5458856875653824184);
}
void car_H_26(double *state, double *unused, double *out_1626918454292429316) {
  H_26(state, unused, out_1626918454292429316);
}
void car_h_27(double *state, double *unused, double *out_6557245939930561414) {
  h_27(state, unused, out_6557245939930561414);
}
void car_H_27(double *state, double *unused, double *out_4587874777346406201) {
  H_27(state, unused, out_4587874777346406201);
}
void car_h_29(double *state, double *unused, double *out_8929723783296544222) {
  h_29(state, unused, out_8929723783296544222);
}
void car_H_29(double *state, double *unused, double *out_1902880121231589106) {
  H_29(state, unused, out_1902880121231589106);
}
void car_h_28(double *state, double *unused, double *out_1555572672269715769) {
  h_28(state, unused, out_1555572672269715769);
}
void car_H_28(double *state, double *unused, double *out_6985279138301119680) {
  H_28(state, unused, out_6985279138301119680);
}
void car_h_31(double *state, double *unused, double *out_8338456258747027724) {
  h_31(state, unused, out_8338456258747027724);
}
void car_H_31(double *state, double *unused, double *out_2253126556525780792) {
  H_31(state, unused, out_2253126556525780792);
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
