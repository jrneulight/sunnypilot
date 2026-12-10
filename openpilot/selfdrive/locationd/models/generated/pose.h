#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1966381548438924353);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4785815855514393974);
void pose_H_mod_fun(double *state, double *out_6145189507866789458);
void pose_f_fun(double *state, double dt, double *out_719994597257404476);
void pose_F_fun(double *state, double dt, double *out_5833514177048094563);
void pose_h_4(double *state, double *unused, double *out_6259001901815330632);
void pose_H_4(double *state, double *unused, double *out_6453472759090803437);
void pose_h_10(double *state, double *unused, double *out_978977112703644112);
void pose_H_10(double *state, double *unused, double *out_2052292642938541114);
void pose_h_13(double *state, double *unused, double *out_1476303959010760821);
void pose_H_13(double *state, double *unused, double *out_8780997489286415378);
void pose_h_14(double *state, double *unused, double *out_7939228692547579700);
void pose_H_14(double *state, double *unused, double *out_8030030458279263650);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}