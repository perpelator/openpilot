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
void err_fun(double *nom_x, double *delta_x, double *out_5073816902658930222) {
   out_5073816902658930222[0] = delta_x[0] + nom_x[0];
   out_5073816902658930222[1] = delta_x[1] + nom_x[1];
   out_5073816902658930222[2] = delta_x[2] + nom_x[2];
   out_5073816902658930222[3] = delta_x[3] + nom_x[3];
   out_5073816902658930222[4] = delta_x[4] + nom_x[4];
   out_5073816902658930222[5] = delta_x[5] + nom_x[5];
   out_5073816902658930222[6] = delta_x[6] + nom_x[6];
   out_5073816902658930222[7] = delta_x[7] + nom_x[7];
   out_5073816902658930222[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7081146239046168869) {
   out_7081146239046168869[0] = -nom_x[0] + true_x[0];
   out_7081146239046168869[1] = -nom_x[1] + true_x[1];
   out_7081146239046168869[2] = -nom_x[2] + true_x[2];
   out_7081146239046168869[3] = -nom_x[3] + true_x[3];
   out_7081146239046168869[4] = -nom_x[4] + true_x[4];
   out_7081146239046168869[5] = -nom_x[5] + true_x[5];
   out_7081146239046168869[6] = -nom_x[6] + true_x[6];
   out_7081146239046168869[7] = -nom_x[7] + true_x[7];
   out_7081146239046168869[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_5910021929802698737) {
   out_5910021929802698737[0] = 1.0;
   out_5910021929802698737[1] = 0.0;
   out_5910021929802698737[2] = 0.0;
   out_5910021929802698737[3] = 0.0;
   out_5910021929802698737[4] = 0.0;
   out_5910021929802698737[5] = 0.0;
   out_5910021929802698737[6] = 0.0;
   out_5910021929802698737[7] = 0.0;
   out_5910021929802698737[8] = 0.0;
   out_5910021929802698737[9] = 0.0;
   out_5910021929802698737[10] = 1.0;
   out_5910021929802698737[11] = 0.0;
   out_5910021929802698737[12] = 0.0;
   out_5910021929802698737[13] = 0.0;
   out_5910021929802698737[14] = 0.0;
   out_5910021929802698737[15] = 0.0;
   out_5910021929802698737[16] = 0.0;
   out_5910021929802698737[17] = 0.0;
   out_5910021929802698737[18] = 0.0;
   out_5910021929802698737[19] = 0.0;
   out_5910021929802698737[20] = 1.0;
   out_5910021929802698737[21] = 0.0;
   out_5910021929802698737[22] = 0.0;
   out_5910021929802698737[23] = 0.0;
   out_5910021929802698737[24] = 0.0;
   out_5910021929802698737[25] = 0.0;
   out_5910021929802698737[26] = 0.0;
   out_5910021929802698737[27] = 0.0;
   out_5910021929802698737[28] = 0.0;
   out_5910021929802698737[29] = 0.0;
   out_5910021929802698737[30] = 1.0;
   out_5910021929802698737[31] = 0.0;
   out_5910021929802698737[32] = 0.0;
   out_5910021929802698737[33] = 0.0;
   out_5910021929802698737[34] = 0.0;
   out_5910021929802698737[35] = 0.0;
   out_5910021929802698737[36] = 0.0;
   out_5910021929802698737[37] = 0.0;
   out_5910021929802698737[38] = 0.0;
   out_5910021929802698737[39] = 0.0;
   out_5910021929802698737[40] = 1.0;
   out_5910021929802698737[41] = 0.0;
   out_5910021929802698737[42] = 0.0;
   out_5910021929802698737[43] = 0.0;
   out_5910021929802698737[44] = 0.0;
   out_5910021929802698737[45] = 0.0;
   out_5910021929802698737[46] = 0.0;
   out_5910021929802698737[47] = 0.0;
   out_5910021929802698737[48] = 0.0;
   out_5910021929802698737[49] = 0.0;
   out_5910021929802698737[50] = 1.0;
   out_5910021929802698737[51] = 0.0;
   out_5910021929802698737[52] = 0.0;
   out_5910021929802698737[53] = 0.0;
   out_5910021929802698737[54] = 0.0;
   out_5910021929802698737[55] = 0.0;
   out_5910021929802698737[56] = 0.0;
   out_5910021929802698737[57] = 0.0;
   out_5910021929802698737[58] = 0.0;
   out_5910021929802698737[59] = 0.0;
   out_5910021929802698737[60] = 1.0;
   out_5910021929802698737[61] = 0.0;
   out_5910021929802698737[62] = 0.0;
   out_5910021929802698737[63] = 0.0;
   out_5910021929802698737[64] = 0.0;
   out_5910021929802698737[65] = 0.0;
   out_5910021929802698737[66] = 0.0;
   out_5910021929802698737[67] = 0.0;
   out_5910021929802698737[68] = 0.0;
   out_5910021929802698737[69] = 0.0;
   out_5910021929802698737[70] = 1.0;
   out_5910021929802698737[71] = 0.0;
   out_5910021929802698737[72] = 0.0;
   out_5910021929802698737[73] = 0.0;
   out_5910021929802698737[74] = 0.0;
   out_5910021929802698737[75] = 0.0;
   out_5910021929802698737[76] = 0.0;
   out_5910021929802698737[77] = 0.0;
   out_5910021929802698737[78] = 0.0;
   out_5910021929802698737[79] = 0.0;
   out_5910021929802698737[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2700258126649316409) {
   out_2700258126649316409[0] = state[0];
   out_2700258126649316409[1] = state[1];
   out_2700258126649316409[2] = state[2];
   out_2700258126649316409[3] = state[3];
   out_2700258126649316409[4] = state[4];
   out_2700258126649316409[5] = dt*((-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]))*state[6] - 9.8100000000000005*state[8] + stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*state[1]) + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*state[4])) + state[5];
   out_2700258126649316409[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2700258126649316409[7] = state[7];
   out_2700258126649316409[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2172009452140278089) {
   out_2172009452140278089[0] = 1;
   out_2172009452140278089[1] = 0;
   out_2172009452140278089[2] = 0;
   out_2172009452140278089[3] = 0;
   out_2172009452140278089[4] = 0;
   out_2172009452140278089[5] = 0;
   out_2172009452140278089[6] = 0;
   out_2172009452140278089[7] = 0;
   out_2172009452140278089[8] = 0;
   out_2172009452140278089[9] = 0;
   out_2172009452140278089[10] = 1;
   out_2172009452140278089[11] = 0;
   out_2172009452140278089[12] = 0;
   out_2172009452140278089[13] = 0;
   out_2172009452140278089[14] = 0;
   out_2172009452140278089[15] = 0;
   out_2172009452140278089[16] = 0;
   out_2172009452140278089[17] = 0;
   out_2172009452140278089[18] = 0;
   out_2172009452140278089[19] = 0;
   out_2172009452140278089[20] = 1;
   out_2172009452140278089[21] = 0;
   out_2172009452140278089[22] = 0;
   out_2172009452140278089[23] = 0;
   out_2172009452140278089[24] = 0;
   out_2172009452140278089[25] = 0;
   out_2172009452140278089[26] = 0;
   out_2172009452140278089[27] = 0;
   out_2172009452140278089[28] = 0;
   out_2172009452140278089[29] = 0;
   out_2172009452140278089[30] = 1;
   out_2172009452140278089[31] = 0;
   out_2172009452140278089[32] = 0;
   out_2172009452140278089[33] = 0;
   out_2172009452140278089[34] = 0;
   out_2172009452140278089[35] = 0;
   out_2172009452140278089[36] = 0;
   out_2172009452140278089[37] = 0;
   out_2172009452140278089[38] = 0;
   out_2172009452140278089[39] = 0;
   out_2172009452140278089[40] = 1;
   out_2172009452140278089[41] = 0;
   out_2172009452140278089[42] = 0;
   out_2172009452140278089[43] = 0;
   out_2172009452140278089[44] = 0;
   out_2172009452140278089[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/(mass*state[1]) + (-stiffness_front - stiffness_rear)*state[5]/(mass*state[4]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/(mass*state[4]));
   out_2172009452140278089[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*pow(state[1], 2));
   out_2172009452140278089[47] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_2172009452140278089[48] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_2172009452140278089[49] = dt*((-1 - (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*pow(state[4], 2)))*state[6] - (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*pow(state[4], 2)));
   out_2172009452140278089[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/(mass*state[4]) + 1;
   out_2172009452140278089[51] = dt*(-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]));
   out_2172009452140278089[52] = dt*stiffness_front*state[0]/(mass*state[1]);
   out_2172009452140278089[53] = -9.8100000000000005*dt;
   out_2172009452140278089[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2172009452140278089[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2172009452140278089[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2172009452140278089[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2172009452140278089[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2172009452140278089[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2172009452140278089[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2172009452140278089[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2172009452140278089[62] = 0;
   out_2172009452140278089[63] = 0;
   out_2172009452140278089[64] = 0;
   out_2172009452140278089[65] = 0;
   out_2172009452140278089[66] = 0;
   out_2172009452140278089[67] = 0;
   out_2172009452140278089[68] = 0;
   out_2172009452140278089[69] = 0;
   out_2172009452140278089[70] = 1;
   out_2172009452140278089[71] = 0;
   out_2172009452140278089[72] = 0;
   out_2172009452140278089[73] = 0;
   out_2172009452140278089[74] = 0;
   out_2172009452140278089[75] = 0;
   out_2172009452140278089[76] = 0;
   out_2172009452140278089[77] = 0;
   out_2172009452140278089[78] = 0;
   out_2172009452140278089[79] = 0;
   out_2172009452140278089[80] = 1;
}
void h_25(double *state, double *unused, double *out_4677505987447226489) {
   out_4677505987447226489[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2816003657010302229) {
   out_2816003657010302229[0] = 0;
   out_2816003657010302229[1] = 0;
   out_2816003657010302229[2] = 0;
   out_2816003657010302229[3] = 0;
   out_2816003657010302229[4] = 0;
   out_2816003657010302229[5] = 0;
   out_2816003657010302229[6] = 1;
   out_2816003657010302229[7] = 0;
   out_2816003657010302229[8] = 0;
}
void h_24(double *state, double *unused, double *out_637087699787576887) {
   out_637087699787576887[0] = state[4];
   out_637087699787576887[1] = state[5];
}
void H_24(double *state, double *unused, double *out_1402975408971893392) {
   out_1402975408971893392[0] = 0;
   out_1402975408971893392[1] = 0;
   out_1402975408971893392[2] = 0;
   out_1402975408971893392[3] = 0;
   out_1402975408971893392[4] = 1;
   out_1402975408971893392[5] = 0;
   out_1402975408971893392[6] = 0;
   out_1402975408971893392[7] = 0;
   out_1402975408971893392[8] = 0;
   out_1402975408971893392[9] = 0;
   out_1402975408971893392[10] = 0;
   out_1402975408971893392[11] = 0;
   out_1402975408971893392[12] = 0;
   out_1402975408971893392[13] = 0;
   out_1402975408971893392[14] = 1;
   out_1402975408971893392[15] = 0;
   out_1402975408971893392[16] = 0;
   out_1402975408971893392[17] = 0;
}
void h_30(double *state, double *unused, double *out_3620589318552454584) {
   out_3620589318552454584[0] = state[4];
}
void H_30(double *state, double *unused, double *out_297670698503053602) {
   out_297670698503053602[0] = 0;
   out_297670698503053602[1] = 0;
   out_297670698503053602[2] = 0;
   out_297670698503053602[3] = 0;
   out_297670698503053602[4] = 1;
   out_297670698503053602[5] = 0;
   out_297670698503053602[6] = 0;
   out_297670698503053602[7] = 0;
   out_297670698503053602[8] = 0;
}
void h_26(double *state, double *unused, double *out_1772495644076649244) {
   out_1772495644076649244[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6557506975884358453) {
   out_6557506975884358453[0] = 0;
   out_6557506975884358453[1] = 0;
   out_6557506975884358453[2] = 0;
   out_6557506975884358453[3] = 0;
   out_6557506975884358453[4] = 0;
   out_6557506975884358453[5] = 0;
   out_6557506975884358453[6] = 0;
   out_6557506975884358453[7] = 1;
   out_6557506975884358453[8] = 0;
}
void h_27(double *state, double *unused, double *out_8203136902201815262) {
   out_8203136902201815262[0] = state[3];
}
void H_27(double *state, double *unused, double *out_1925923372680889615) {
   out_1925923372680889615[0] = 0;
   out_1925923372680889615[1] = 0;
   out_1925923372680889615[2] = 0;
   out_1925923372680889615[3] = 1;
   out_1925923372680889615[4] = 0;
   out_1925923372680889615[5] = 0;
   out_1925923372680889615[6] = 0;
   out_1925923372680889615[7] = 0;
   out_1925923372680889615[8] = 0;
}
void h_29(double *state, double *unused, double *out_6606157643253714004) {
   out_6606157643253714004[0] = state[1];
}
void H_29(double *state, double *unused, double *out_212560645811338582) {
   out_212560645811338582[0] = 0;
   out_212560645811338582[1] = 1;
   out_212560645811338582[2] = 0;
   out_212560645811338582[3] = 0;
   out_212560645811338582[4] = 0;
   out_212560645811338582[5] = 0;
   out_212560645811338582[6] = 0;
   out_212560645811338582[7] = 0;
   out_212560645811338582[8] = 0;
}
void h_28(double *state, double *unused, double *out_202519917442411391) {
   out_202519917442411391[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4869838371258191992) {
   out_4869838371258191992[0] = 1;
   out_4869838371258191992[1] = 0;
   out_4869838371258191992[2] = 0;
   out_4869838371258191992[3] = 0;
   out_4869838371258191992[4] = 0;
   out_4869838371258191992[5] = 0;
   out_4869838371258191992[6] = 0;
   out_4869838371258191992[7] = 0;
   out_4869838371258191992[8] = 0;
}
void h_31(double *state, double *unused, double *out_3083657799363541430) {
   out_3083657799363541430[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2785357695133341801) {
   out_2785357695133341801[0] = 0;
   out_2785357695133341801[1] = 0;
   out_2785357695133341801[2] = 0;
   out_2785357695133341801[3] = 0;
   out_2785357695133341801[4] = 0;
   out_2785357695133341801[5] = 0;
   out_2785357695133341801[6] = 0;
   out_2785357695133341801[7] = 0;
   out_2785357695133341801[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_5073816902658930222) {
  err_fun(nom_x, delta_x, out_5073816902658930222);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7081146239046168869) {
  inv_err_fun(nom_x, true_x, out_7081146239046168869);
}
void car_H_mod_fun(double *state, double *out_5910021929802698737) {
  H_mod_fun(state, out_5910021929802698737);
}
void car_f_fun(double *state, double dt, double *out_2700258126649316409) {
  f_fun(state,  dt, out_2700258126649316409);
}
void car_F_fun(double *state, double dt, double *out_2172009452140278089) {
  F_fun(state,  dt, out_2172009452140278089);
}
void car_h_25(double *state, double *unused, double *out_4677505987447226489) {
  h_25(state, unused, out_4677505987447226489);
}
void car_H_25(double *state, double *unused, double *out_2816003657010302229) {
  H_25(state, unused, out_2816003657010302229);
}
void car_h_24(double *state, double *unused, double *out_637087699787576887) {
  h_24(state, unused, out_637087699787576887);
}
void car_H_24(double *state, double *unused, double *out_1402975408971893392) {
  H_24(state, unused, out_1402975408971893392);
}
void car_h_30(double *state, double *unused, double *out_3620589318552454584) {
  h_30(state, unused, out_3620589318552454584);
}
void car_H_30(double *state, double *unused, double *out_297670698503053602) {
  H_30(state, unused, out_297670698503053602);
}
void car_h_26(double *state, double *unused, double *out_1772495644076649244) {
  h_26(state, unused, out_1772495644076649244);
}
void car_H_26(double *state, double *unused, double *out_6557506975884358453) {
  H_26(state, unused, out_6557506975884358453);
}
void car_h_27(double *state, double *unused, double *out_8203136902201815262) {
  h_27(state, unused, out_8203136902201815262);
}
void car_H_27(double *state, double *unused, double *out_1925923372680889615) {
  H_27(state, unused, out_1925923372680889615);
}
void car_h_29(double *state, double *unused, double *out_6606157643253714004) {
  h_29(state, unused, out_6606157643253714004);
}
void car_H_29(double *state, double *unused, double *out_212560645811338582) {
  H_29(state, unused, out_212560645811338582);
}
void car_h_28(double *state, double *unused, double *out_202519917442411391) {
  h_28(state, unused, out_202519917442411391);
}
void car_H_28(double *state, double *unused, double *out_4869838371258191992) {
  H_28(state, unused, out_4869838371258191992);
}
void car_h_31(double *state, double *unused, double *out_3083657799363541430) {
  h_31(state, unused, out_3083657799363541430);
}
void car_H_31(double *state, double *unused, double *out_2785357695133341801) {
  H_31(state, unused, out_2785357695133341801);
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
