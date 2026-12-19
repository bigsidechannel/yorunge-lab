/** @file game.h
 * @brief Atışlar, görev geçişleri ve deney kayıtları.
 */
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
/** @brief İlk görevi 35 derece, 10 m/s ve boş geçmişle oluşturur.
 */
Game game_start(void);
/** @brief Açıya derece, hıza m/s cinsinden artış ekler.
 * @param[in,out] g Çağırana ait durum. Uçuşta ve oyun sonunda değişmez.
 * @param angle Derece farkı. Son açı 20–70 derece aralığında tutulur.
 * @param speed Hız farkı. Son hız 8–13 m/s aralığında tutulur.
 */
void adjust(Game *g, int angle, int speed);
/** @brief Atışı başlatır, isabette ilerler, oyun sonunda yeniden başlatır. Uçuşta etkisizdir.
 */
void launch(Game *g);
/** @brief Uçuşu ilerletir ve ilk temas sonucunu bir kez kaydeder.
 * @param[in,out] g Çağırana ait oyun durumu.
 * @param seconds Geçen süre (s), negatif olmamalıdır.
 */
void advance(Game *g, double seconds);
/** @brief Başlangıç eğimini döndürür. Birimsizdir.
 */
double slope(const Game *g);
/** @brief Parabolün ikinci derece katsayısını döndürür (1/m).
 */
double curvature(const Game *g);
/** @brief Yatay x uzaklığındaki teorik yüksekliği döndürür. İki değer de metre cinsindendir.
 */
double altitude(const Game *g, double x);
/** @brief Engelsiz uçuşun yatay menzilini metre cinsinden döndürür.
 */
double range(const Game *g);
/** @brief Engel veya zeminle ilk temasın yatay konumunu metre cinsinden döndürür.
 */
double stop_x(const Game *g);
#endif
