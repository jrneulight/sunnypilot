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
void car_err_fun(double *nom_x, double *delta_x, double *out_3842893993985666353);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5507551452381929454);
void car_H_mod_fun(double *state, double *out_6487787276631565966);
void car_f_fun(double *state, double dt, double *out_1028715626376119354);
void car_F_fun(double *state, double dt, double *out_8009477009294454283);
void car_h_25(double *state, double *unused, double *out_7082309850979202868);
void car_H_25(double *state, double *unused, double *out_2705400949280671271);
void car_h_24(double *state, double *unused, double *out_8543632938749359149);
void car_H_24(double *state, double *unused, double *out_528186525673521298);
void car_h_30(double *state, double *unused, double *out_109239261876308928);
void car_H_30(double *state, double *unused, double *out_187067990773422644);
void car_h_26(double *state, double *unused, double *out_5761342797456139549);
void car_H_26(double *state, double *unused, double *out_6446904268154727495);
void car_h_27(double *state, double *unused, double *out_1856402635143877921);
void car_H_27(double *state, double *unused, double *out_2361831302573847555);
void car_h_29(double *state, double *unused, double *out_1581208572859372032);
void car_H_29(double *state, double *unused, double *out_323163353540969540);
void car_h_28(double *state, double *unused, double *out_3145270632516967724);
void car_H_28(double *state, double *unused, double *out_4759235663528561034);
void car_h_31(double *state, double *unused, double *out_7726984694476326398);
void car_H_31(double *state, double *unused, double *out_7073112370388078971);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}