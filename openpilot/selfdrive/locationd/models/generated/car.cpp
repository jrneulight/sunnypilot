#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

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
void err_fun(double *nom_x, double *delta_x, double *out_3842893993985666353) {
   out_3842893993985666353[0] = delta_x[0] + nom_x[0];
   out_3842893993985666353[1] = delta_x[1] + nom_x[1];
   out_3842893993985666353[2] = delta_x[2] + nom_x[2];
   out_3842893993985666353[3] = delta_x[3] + nom_x[3];
   out_3842893993985666353[4] = delta_x[4] + nom_x[4];
   out_3842893993985666353[5] = delta_x[5] + nom_x[5];
   out_3842893993985666353[6] = delta_x[6] + nom_x[6];
   out_3842893993985666353[7] = delta_x[7] + nom_x[7];
   out_3842893993985666353[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5507551452381929454) {
   out_5507551452381929454[0] = -nom_x[0] + true_x[0];
   out_5507551452381929454[1] = -nom_x[1] + true_x[1];
   out_5507551452381929454[2] = -nom_x[2] + true_x[2];
   out_5507551452381929454[3] = -nom_x[3] + true_x[3];
   out_5507551452381929454[4] = -nom_x[4] + true_x[4];
   out_5507551452381929454[5] = -nom_x[5] + true_x[5];
   out_5507551452381929454[6] = -nom_x[6] + true_x[6];
   out_5507551452381929454[7] = -nom_x[7] + true_x[7];
   out_5507551452381929454[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6487787276631565966) {
   out_6487787276631565966[0] = 1.0;
   out_6487787276631565966[1] = 0.0;
   out_6487787276631565966[2] = 0.0;
   out_6487787276631565966[3] = 0.0;
   out_6487787276631565966[4] = 0.0;
   out_6487787276631565966[5] = 0.0;
   out_6487787276631565966[6] = 0.0;
   out_6487787276631565966[7] = 0.0;
   out_6487787276631565966[8] = 0.0;
   out_6487787276631565966[9] = 0.0;
   out_6487787276631565966[10] = 1.0;
   out_6487787276631565966[11] = 0.0;
   out_6487787276631565966[12] = 0.0;
   out_6487787276631565966[13] = 0.0;
   out_6487787276631565966[14] = 0.0;
   out_6487787276631565966[15] = 0.0;
   out_6487787276631565966[16] = 0.0;
   out_6487787276631565966[17] = 0.0;
   out_6487787276631565966[18] = 0.0;
   out_6487787276631565966[19] = 0.0;
   out_6487787276631565966[20] = 1.0;
   out_6487787276631565966[21] = 0.0;
   out_6487787276631565966[22] = 0.0;
   out_6487787276631565966[23] = 0.0;
   out_6487787276631565966[24] = 0.0;
   out_6487787276631565966[25] = 0.0;
   out_6487787276631565966[26] = 0.0;
   out_6487787276631565966[27] = 0.0;
   out_6487787276631565966[28] = 0.0;
   out_6487787276631565966[29] = 0.0;
   out_6487787276631565966[30] = 1.0;
   out_6487787276631565966[31] = 0.0;
   out_6487787276631565966[32] = 0.0;
   out_6487787276631565966[33] = 0.0;
   out_6487787276631565966[34] = 0.0;
   out_6487787276631565966[35] = 0.0;
   out_6487787276631565966[36] = 0.0;
   out_6487787276631565966[37] = 0.0;
   out_6487787276631565966[38] = 0.0;
   out_6487787276631565966[39] = 0.0;
   out_6487787276631565966[40] = 1.0;
   out_6487787276631565966[41] = 0.0;
   out_6487787276631565966[42] = 0.0;
   out_6487787276631565966[43] = 0.0;
   out_6487787276631565966[44] = 0.0;
   out_6487787276631565966[45] = 0.0;
   out_6487787276631565966[46] = 0.0;
   out_6487787276631565966[47] = 0.0;
   out_6487787276631565966[48] = 0.0;
   out_6487787276631565966[49] = 0.0;
   out_6487787276631565966[50] = 1.0;
   out_6487787276631565966[51] = 0.0;
   out_6487787276631565966[52] = 0.0;
   out_6487787276631565966[53] = 0.0;
   out_6487787276631565966[54] = 0.0;
   out_6487787276631565966[55] = 0.0;
   out_6487787276631565966[56] = 0.0;
   out_6487787276631565966[57] = 0.0;
   out_6487787276631565966[58] = 0.0;
   out_6487787276631565966[59] = 0.0;
   out_6487787276631565966[60] = 1.0;
   out_6487787276631565966[61] = 0.0;
   out_6487787276631565966[62] = 0.0;
   out_6487787276631565966[63] = 0.0;
   out_6487787276631565966[64] = 0.0;
   out_6487787276631565966[65] = 0.0;
   out_6487787276631565966[66] = 0.0;
   out_6487787276631565966[67] = 0.0;
   out_6487787276631565966[68] = 0.0;
   out_6487787276631565966[69] = 0.0;
   out_6487787276631565966[70] = 1.0;
   out_6487787276631565966[71] = 0.0;
   out_6487787276631565966[72] = 0.0;
   out_6487787276631565966[73] = 0.0;
   out_6487787276631565966[74] = 0.0;
   out_6487787276631565966[75] = 0.0;
   out_6487787276631565966[76] = 0.0;
   out_6487787276631565966[77] = 0.0;
   out_6487787276631565966[78] = 0.0;
   out_6487787276631565966[79] = 0.0;
   out_6487787276631565966[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_1028715626376119354) {
   out_1028715626376119354[0] = state[0];
   out_1028715626376119354[1] = state[1];
   out_1028715626376119354[2] = state[2];
   out_1028715626376119354[3] = state[3];
   out_1028715626376119354[4] = state[4];
   out_1028715626376119354[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_1028715626376119354[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_1028715626376119354[7] = state[7];
   out_1028715626376119354[8] = state[8];
}
void F_fun(double *state, double dt, double *out_8009477009294454283) {
   out_8009477009294454283[0] = 1;
   out_8009477009294454283[1] = 0;
   out_8009477009294454283[2] = 0;
   out_8009477009294454283[3] = 0;
   out_8009477009294454283[4] = 0;
   out_8009477009294454283[5] = 0;
   out_8009477009294454283[6] = 0;
   out_8009477009294454283[7] = 0;
   out_8009477009294454283[8] = 0;
   out_8009477009294454283[9] = 0;
   out_8009477009294454283[10] = 1;
   out_8009477009294454283[11] = 0;
   out_8009477009294454283[12] = 0;
   out_8009477009294454283[13] = 0;
   out_8009477009294454283[14] = 0;
   out_8009477009294454283[15] = 0;
   out_8009477009294454283[16] = 0;
   out_8009477009294454283[17] = 0;
   out_8009477009294454283[18] = 0;
   out_8009477009294454283[19] = 0;
   out_8009477009294454283[20] = 1;
   out_8009477009294454283[21] = 0;
   out_8009477009294454283[22] = 0;
   out_8009477009294454283[23] = 0;
   out_8009477009294454283[24] = 0;
   out_8009477009294454283[25] = 0;
   out_8009477009294454283[26] = 0;
   out_8009477009294454283[27] = 0;
   out_8009477009294454283[28] = 0;
   out_8009477009294454283[29] = 0;
   out_8009477009294454283[30] = 1;
   out_8009477009294454283[31] = 0;
   out_8009477009294454283[32] = 0;
   out_8009477009294454283[33] = 0;
   out_8009477009294454283[34] = 0;
   out_8009477009294454283[35] = 0;
   out_8009477009294454283[36] = 0;
   out_8009477009294454283[37] = 0;
   out_8009477009294454283[38] = 0;
   out_8009477009294454283[39] = 0;
   out_8009477009294454283[40] = 1;
   out_8009477009294454283[41] = 0;
   out_8009477009294454283[42] = 0;
   out_8009477009294454283[43] = 0;
   out_8009477009294454283[44] = 0;
   out_8009477009294454283[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_8009477009294454283[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_8009477009294454283[47] = -dt*stiffness_front*state[0]/state[1];
   out_8009477009294454283[48] = -dt*stiffness_front*state[0]/state[1];
   out_8009477009294454283[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_8009477009294454283[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_8009477009294454283[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_8009477009294454283[52] = dt*stiffness_front*state[0]/state[1];
   out_8009477009294454283[53] = -9.8100000000000005*dt;
   out_8009477009294454283[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_8009477009294454283[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_8009477009294454283[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8009477009294454283[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8009477009294454283[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_8009477009294454283[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_8009477009294454283[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_8009477009294454283[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8009477009294454283[62] = 0;
   out_8009477009294454283[63] = 0;
   out_8009477009294454283[64] = 0;
   out_8009477009294454283[65] = 0;
   out_8009477009294454283[66] = 0;
   out_8009477009294454283[67] = 0;
   out_8009477009294454283[68] = 0;
   out_8009477009294454283[69] = 0;
   out_8009477009294454283[70] = 1;
   out_8009477009294454283[71] = 0;
   out_8009477009294454283[72] = 0;
   out_8009477009294454283[73] = 0;
   out_8009477009294454283[74] = 0;
   out_8009477009294454283[75] = 0;
   out_8009477009294454283[76] = 0;
   out_8009477009294454283[77] = 0;
   out_8009477009294454283[78] = 0;
   out_8009477009294454283[79] = 0;
   out_8009477009294454283[80] = 1;
}
void h_25(double *state, double *unused, double *out_7082309850979202868) {
   out_7082309850979202868[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2705400949280671271) {
   out_2705400949280671271[0] = 0;
   out_2705400949280671271[1] = 0;
   out_2705400949280671271[2] = 0;
   out_2705400949280671271[3] = 0;
   out_2705400949280671271[4] = 0;
   out_2705400949280671271[5] = 0;
   out_2705400949280671271[6] = 1;
   out_2705400949280671271[7] = 0;
   out_2705400949280671271[8] = 0;
}
void h_24(double *state, double *unused, double *out_8543632938749359149) {
   out_8543632938749359149[0] = state[4];
   out_8543632938749359149[1] = state[5];
}
void H_24(double *state, double *unused, double *out_528186525673521298) {
   out_528186525673521298[0] = 0;
   out_528186525673521298[1] = 0;
   out_528186525673521298[2] = 0;
   out_528186525673521298[3] = 0;
   out_528186525673521298[4] = 1;
   out_528186525673521298[5] = 0;
   out_528186525673521298[6] = 0;
   out_528186525673521298[7] = 0;
   out_528186525673521298[8] = 0;
   out_528186525673521298[9] = 0;
   out_528186525673521298[10] = 0;
   out_528186525673521298[11] = 0;
   out_528186525673521298[12] = 0;
   out_528186525673521298[13] = 0;
   out_528186525673521298[14] = 1;
   out_528186525673521298[15] = 0;
   out_528186525673521298[16] = 0;
   out_528186525673521298[17] = 0;
}
void h_30(double *state, double *unused, double *out_109239261876308928) {
   out_109239261876308928[0] = state[4];
}
void H_30(double *state, double *unused, double *out_187067990773422644) {
   out_187067990773422644[0] = 0;
   out_187067990773422644[1] = 0;
   out_187067990773422644[2] = 0;
   out_187067990773422644[3] = 0;
   out_187067990773422644[4] = 1;
   out_187067990773422644[5] = 0;
   out_187067990773422644[6] = 0;
   out_187067990773422644[7] = 0;
   out_187067990773422644[8] = 0;
}
void h_26(double *state, double *unused, double *out_5761342797456139549) {
   out_5761342797456139549[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6446904268154727495) {
   out_6446904268154727495[0] = 0;
   out_6446904268154727495[1] = 0;
   out_6446904268154727495[2] = 0;
   out_6446904268154727495[3] = 0;
   out_6446904268154727495[4] = 0;
   out_6446904268154727495[5] = 0;
   out_6446904268154727495[6] = 0;
   out_6446904268154727495[7] = 1;
   out_6446904268154727495[8] = 0;
}
void h_27(double *state, double *unused, double *out_1856402635143877921) {
   out_1856402635143877921[0] = state[3];
}
void H_27(double *state, double *unused, double *out_2361831302573847555) {
   out_2361831302573847555[0] = 0;
   out_2361831302573847555[1] = 0;
   out_2361831302573847555[2] = 0;
   out_2361831302573847555[3] = 1;
   out_2361831302573847555[4] = 0;
   out_2361831302573847555[5] = 0;
   out_2361831302573847555[6] = 0;
   out_2361831302573847555[7] = 0;
   out_2361831302573847555[8] = 0;
}
void h_29(double *state, double *unused, double *out_1581208572859372032) {
   out_1581208572859372032[0] = state[1];
}
void H_29(double *state, double *unused, double *out_323163353540969540) {
   out_323163353540969540[0] = 0;
   out_323163353540969540[1] = 1;
   out_323163353540969540[2] = 0;
   out_323163353540969540[3] = 0;
   out_323163353540969540[4] = 0;
   out_323163353540969540[5] = 0;
   out_323163353540969540[6] = 0;
   out_323163353540969540[7] = 0;
   out_323163353540969540[8] = 0;
}
void h_28(double *state, double *unused, double *out_3145270632516967724) {
   out_3145270632516967724[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4759235663528561034) {
   out_4759235663528561034[0] = 1;
   out_4759235663528561034[1] = 0;
   out_4759235663528561034[2] = 0;
   out_4759235663528561034[3] = 0;
   out_4759235663528561034[4] = 0;
   out_4759235663528561034[5] = 0;
   out_4759235663528561034[6] = 0;
   out_4759235663528561034[7] = 0;
   out_4759235663528561034[8] = 0;
}
void h_31(double *state, double *unused, double *out_7726984694476326398) {
   out_7726984694476326398[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7073112370388078971) {
   out_7073112370388078971[0] = 0;
   out_7073112370388078971[1] = 0;
   out_7073112370388078971[2] = 0;
   out_7073112370388078971[3] = 0;
   out_7073112370388078971[4] = 0;
   out_7073112370388078971[5] = 0;
   out_7073112370388078971[6] = 0;
   out_7073112370388078971[7] = 0;
   out_7073112370388078971[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_3842893993985666353) {
  err_fun(nom_x, delta_x, out_3842893993985666353);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5507551452381929454) {
  inv_err_fun(nom_x, true_x, out_5507551452381929454);
}
void car_H_mod_fun(double *state, double *out_6487787276631565966) {
  H_mod_fun(state, out_6487787276631565966);
}
void car_f_fun(double *state, double dt, double *out_1028715626376119354) {
  f_fun(state,  dt, out_1028715626376119354);
}
void car_F_fun(double *state, double dt, double *out_8009477009294454283) {
  F_fun(state,  dt, out_8009477009294454283);
}
void car_h_25(double *state, double *unused, double *out_7082309850979202868) {
  h_25(state, unused, out_7082309850979202868);
}
void car_H_25(double *state, double *unused, double *out_2705400949280671271) {
  H_25(state, unused, out_2705400949280671271);
}
void car_h_24(double *state, double *unused, double *out_8543632938749359149) {
  h_24(state, unused, out_8543632938749359149);
}
void car_H_24(double *state, double *unused, double *out_528186525673521298) {
  H_24(state, unused, out_528186525673521298);
}
void car_h_30(double *state, double *unused, double *out_109239261876308928) {
  h_30(state, unused, out_109239261876308928);
}
void car_H_30(double *state, double *unused, double *out_187067990773422644) {
  H_30(state, unused, out_187067990773422644);
}
void car_h_26(double *state, double *unused, double *out_5761342797456139549) {
  h_26(state, unused, out_5761342797456139549);
}
void car_H_26(double *state, double *unused, double *out_6446904268154727495) {
  H_26(state, unused, out_6446904268154727495);
}
void car_h_27(double *state, double *unused, double *out_1856402635143877921) {
  h_27(state, unused, out_1856402635143877921);
}
void car_H_27(double *state, double *unused, double *out_2361831302573847555) {
  H_27(state, unused, out_2361831302573847555);
}
void car_h_29(double *state, double *unused, double *out_1581208572859372032) {
  h_29(state, unused, out_1581208572859372032);
}
void car_H_29(double *state, double *unused, double *out_323163353540969540) {
  H_29(state, unused, out_323163353540969540);
}
void car_h_28(double *state, double *unused, double *out_3145270632516967724) {
  h_28(state, unused, out_3145270632516967724);
}
void car_H_28(double *state, double *unused, double *out_4759235663528561034) {
  H_28(state, unused, out_4759235663528561034);
}
void car_h_31(double *state, double *unused, double *out_7726984694476326398) {
  h_31(state, unused, out_7726984694476326398);
}
void car_H_31(double *state, double *unused, double *out_7073112370388078971) {
  H_31(state, unused, out_7073112370388078971);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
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
