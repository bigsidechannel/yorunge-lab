/** @file game.h
 * @brief Atışlar, görev geçişleri, ana menü, çoklu dil, erişilebilirlik ve
 * profil kaydı.
 */
#ifndef GAME_H
#define GAME_H
#include <stdbool.h>
enum { LEVELS = 3, HISTORY = 12 };
typedef struct {
  const char *name;
  const char *name_en;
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
  int count;
  int hits;
  double mean_error;
} TrialStats;
typedef struct {
  int level, angle, speed;
  State state;
  double x;
  Trial trials[HISTORY];
  int count;
  bool menu;
  int filter_speed;
  bool english;
  int color_mode;
  bool cleared[LEVELS];
  double best_error[LEVELS];
  int gravity_mode;
  int wind_level;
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
/** @brief Atışı başlatır, isabette ilerler, menüde seçili görevi açar.
 */
void launch(Game *g);
/** @brief Uçuşu ilerletir ve ilk temas sonucunu bir kez kaydeder.
 * @param[in,out] g Çağırana ait oyun durumu.
 * @param seconds Geçen süre (s), negatif olmamalıdır.
 */
void advance(Game *g, double seconds);
/** @brief Ana menüyü açar veya kapatır. Uçuş sırasında etkisizdir.
 */
void toggle_menu(Game *g);
/** @brief Belirtilen görevi (0..LEVELS-1) temiz deney kaydıyla başlatır.
 */
void select_mission(Game *g, int level);
/** @brief Mevcut görevi temiz deney kaydıyla yeniden başlatır.
 */
void reset_mission(Game *g);
/** @brief Deney filtresini 0 (tüm hızlar) veya 8..13 m/s olarak ayarlar.
 */
void set_speed_filter(Game *g, int speed);
/** @brief Deney filtresini sırayla tüm hızlar ve 8..13 m/s arasında döndürür.
 */
void cycle_speed_filter(Game *g);
/** @brief Arayüz dilini Türkçe ve İngilizce arasında değiştirir.
 */
void toggle_language(Game *g);
/** @brief Standart ve renk körlüğü/yüksek karşıtlık paleti arasında geçer.
 */
void toggle_color_mode(Game *g);
/** @brief Yerçekimini Dünya (10.0), Mars (3.71) ve Ay (1.62 m/s²) arasında
 * döndürür.
 */
void cycle_gravity(Game *g);
/** @brief Etkin yerçekimi ivmesini (m/s²) döndürür.
 */
double gravity_value(const Game *g);
/** @brief Yatay rüzgar hızını (0, +1, -1 m/s) arasında döndürür.
 */
void cycle_wind(Game *g);
/** @brief Kayıtlı son atışın açı ve hızıyla uçuşu yeniden oynatır.
 */
bool replay_last_shot(Game *g);
/** @brief Mevcut deney kayıtlarını CSV dosyası olarak dışa aktarır.
 */
bool game_export_csv(const Game *g, const char *path);
/** @brief Dil, erişilebilirlik ve görev ilerlemesini sağlama toplamlı dosyaya
 * kaydeder.
 */
bool game_save_profile(const Game *g, const char *path);
/** @brief Sağlama toplamlı profil dosyasını yükler; bozuksa durumu korur.
 */
bool game_load_profile(Game *g, const char *path);
/** @brief Etkin hız filtresine uyan atışların örneklem ve ortalama hatasını
 * döndürür.
 */
TrialStats trial_stats(const Game *g);
/** @brief Başlangıç eğimini döndürür. Birimsizdir.
 */
double slope(const Game *g);
/** @brief Parabolün ikinci derece katsayısını döndürür (1/m).
 */
double curvature(const Game *g);
/** @brief Yatay x uzaklığındaki teorik yüksekliği döndürür. İki değer de metre
 * cinsindendir.
 */
double altitude(const Game *g, double x);
/** @brief Yatay x konumundaki parabol teğet açısını radyan cinsinden döndürür.
 */
double tangent_angle(const Game *g, double x);
/** @brief Engelsiz uçuşun yatay menzilini metre cinsinden döndürür.
 */
double range(const Game *g);
/** @brief Parabolün analitik tepe noktası ve uçuş süresi özeti. */
typedef struct {
  double t_peak;   /**< Tepe noktasına ulaşma süresi (saniye). */
  double t_flight; /**< Toplam engelsiz uçuş süresi (saniye). */
  double x_peak;   /**< Tepe noktasının yatay konumu (metre). */
  double y_peak;   /**< Tepe noktasının maksimum yüksekliği (metre). */
  double range_x;  /**< Toplam engelsiz yatay menzil (metre). */
} ParabolaAnalytics;
/** @brief Seçili açı, hız, yerçekimi ve rüzgar için parabol analitiğini
 * hesaplar.
 */
ParabolaAnalytics game_parabola_analytics(const Game *g);
/** @brief Engel veya zeminle ilk temasın yatay konumunu metre cinsinden
 * döndürür.
 */
double stop_x(const Game *g);
#endif
