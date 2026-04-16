#pragma once

#ifdef __cplusplus
extern "C" {
#endif

typedef struct data Data;
typedef struct point Point;
typedef struct route Route;
typedef struct instruction Instruction;

Route* route_new();
Route* route_new_set(Point* p);
void route_delete(Route* r);

void route_run(Route* r);
void route_pop_inst(Route* r);
void route_push_inst(Route* r, Instruction* inst);
const Data* route_get_data(const Route* r);

Instruction* inst_start_new();
Instruction* inst_finish_new();
Instruction* inst_turn_new(int deg);
Instruction* inst_ringroad_new(int leaveSrc, int numSrc);
Instruction* inst_forward_new(double dist);
void inst_delete(Instruction* inst);

Data* data_new();
void data_delete(Data* d);

const Point* data_get_coord(const Data* d);
int data_get_deg(const Data* d);
int data_check_run(const Data* d);

Point* point_new();
Point* point_new_set(double x, double y);
void point_delete(Point* p);

void point_set_x_y(Point* p, double x, double y);
double point_get_x(const Point* p);
double point_get_y(const Point* p);

#ifdef __cplusplus
}
#endif
