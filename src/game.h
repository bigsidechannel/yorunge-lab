#ifndef GAME_H
#define GAME_H
enum { LEVELS = 3, HISTORY = 12 };
typedef struct {
  const char *name;
  double target, radius, wall, height;
} Mission;
extern const Mission missions[LEVELS];
typedef enum { AIM, FLIGHT, MISS, BLOCKED, HIT, COMPLETE } State;
typedef struct {
  int angle, speed;
  double error;
  State result;
} Trial;
typedef struct {
  int level, angle, speed;
  State state;
  double x;
  Trial trials[HISTORY];
  int count;
} Game;
Game game_start(void);
void adjust(Game *g, int angle, int speed);
void launch(Game *g);
void advance(Game *g, double seconds);
double slope(const Game *g);
double curvature(const Game *g);
double altitude(const Game *g, double x);
double range(const Game *g);
double stop_x(const Game *g);
#endif
