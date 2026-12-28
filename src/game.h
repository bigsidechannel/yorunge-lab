#ifndef YORUNGE_GAME_H
#define YORUNGE_GAME_H
#include <stdbool.h>
#include <stdint.h>
/** @file game.h
 * @brief Parabolik ve çekim kuyulu 2B uçuş fiziği, 12 görevlik kampanya,
 * hareketli kapı/hedef, sekme platformu, çoklu yıldız, günlük/sonsuz mod ve
 * deney geçmişi.
 */
enum {
  LEVELS = 12,    /**< Kampanya görev sayısı. */
  HISTORY = 12,   /**< Grafikte saklanan en son atış sayısı. */
  MAX_STARS = 3,  /**< Görev başına en fazla toplanabilir enerji yıldızı. */
  TRAIL_MAX = 256 /**< Canlı uçuş izi nokta kapasitesi. */
};
/** @brief Bir görevin coğrafyası, kapısı, çekim kuyusu, yıldızları ve ortamı. */
typedef struct {
  const char *name;            /**< Türkçe görev adı. */
  const char *name_en;         /**< İngilizce görev adı. */
  double target;               /**< Hedef merkezi x konumu (m). */
  double radius;               /**< İsabet yarıçapı (m). */
  double wall;                 /**< Alt engel x konumu (m); 0 ise yok. */
  double height;               /**< Alt engel yüksekliği (m). */
  double gate_x;               /**< Yörünge kapısı x konumu (m); 0 ise yok. */
  double gate_lo;              /**< Kapı alt geçiş yüksekliği (m). */
  double gate_hi;              /**< Kapı üst geçiş yüksekliği (m). */
  double gate_amp;             /**< Hareketli kapı dikey salınım genliği (m). */
  int star_count;              /**< Toplanabilir yıldız sayısı [0..MAX_STARS]. */
  double star_x[MAX_STARS];    /**< Yıldız x konumları (m). */
  double star_y[MAX_STARS];    /**< Yıldız y konumları (m). */
  int default_gravity;         /**< 0=Dünya, 1=Mars, 2=Ay. */
  int default_wind;            /**< -1, 0, +1 m/s. */
  double pad_x;                /**< Zıplama platformu x konumu (m); 0 ise yok. */
  double pad_r;                /**< Zıplama platformu yarı genişliği (m). */
  double target_amp;           /**< Hareketli hedef salınım genliği (m). */
  double well_x;               /**< Çekim kuyusu x konumu (m). */
  double well_y;               /**< Çekim kuyusu y konumu (m). */
  double well_mu;              /**< >0 çekici gezegen, <0 itici çekirdek, 0 yok. */
  double well_radius;          /**< Çekirdek çarpışma yarıçapı (m). */
} Mission;
/** @brief Oyunun ayrık durumları. */
/** @brief Görev Atölyesi etkileşimli yerleştirme araçları. */
typedef enum {
  SB_TOOL_TARGET = 0, /**< İniş hedefini yerleştir. */
  SB_TOOL_WELL = 1,   /**< Çekim veya itme kuyusunu yerleştir. */
  SB_TOOL_WALL = 2,   /**< Engel duvarı yerleştir. */
  SB_TOOL_PAD = 3,    /**< Sekme platformu yerleştir. */
  SB_TOOL_STAR = 4,   /**< Toplanabilir enerji yıldızı ekle. */
  SB_TOOL_AIM = 5     /**< Nişan al ve test atışı yap. */
} SandboxTool;
typedef enum {
  AIM,      /**< Nişan alma; açı ve hız ayarlanır. */
  FLIGHT,   /**< Kapsül uçuşta. */
  MISS,     /**< Hedef dışında zemine indi veya alandan çıktı. */
  BLOCKED,  /**< Engel, kapı sütunu veya gezegen çekirdeğine çarptı. */
  HIT,      /**< İniş bölgesine isabet etti. */
  COMPLETE, /**< Tüm kampanya görevleri tamamlandı. */
} State;
/** @brief Tek bir tamamlanmış atışın deney kaydı. */
typedef struct {
  int angle;    /**< Atış açısı (derece). */
  int speed;    /**< Atış hızı (m/s). */
  double error; /**< Hedef merkezine yatay hata (m). */
  State result; /**< Sonuç: MISS, BLOCKED veya HIT. */
} Trial;
/** @brief Deney tablosunun özet istatistiği. */
typedef struct {
  int count;         /**< Filtreye uyan atış sayısı. */
  int hits;          /**< Filtreye uyan isabet sayısı. */
  double mean_error; /**< Ortalama yatay hata (m). */
} TrialStats;
/** @brief Çağıranın sahip olduğu tam oyun durumu. */
typedef struct {
  int level;                   /**< Etkin kampanya görev dizini [0, LEVELS). */
  int angle;                   /**< Seçili açı [20, 70] derece. */
  int speed;                   /**< Seçili hız [8, 13] m/s. */
  double x;                    /**< Kapsülün yatay konumu (m). */
  double y;                    /**< Kapsülün dikey konumu (m). */
  double vx_cur, vy_cur;       /**< Anlık hız bileşenleri (m/s). */
  double flight_time;          /**< Mevcut uçuşta geçen süre (s). */
  double sub_accum;            /**< RK2 alt adım birikimi (s). */
  int trail_count;             /**< Kaydedilen uçuş izi nokta sayısı. */
  double trail_x[TRAIL_MAX];   /**< Uçuş izi x noktaları (m). */
  double trail_y[TRAIL_MAX];   /**< Uçuş izi y noktaları (m). */
  State state;                 /**< Güncel durum. */
  int count;                   /**< Mevcut görevdeki kayıtlı atış sayısı. */
  Trial trials[HISTORY];       /**< Son HISTORY atış kaydı. */
  bool menu;                   /**< Ana menü açık mı? */
  int filter_speed;            /**< Sabit hız filtresi: 0=tümü, 8..13 m/s. */
  bool english;                /**< Dil seçimi: false=TR, true=EN. */
  int color_mode;              /**< 0=varsayılan, 1=yüksek karşıtlık. */
  int gravity_mode;            /**< 0=Dünya (10.0), 1=Mars (3.71), 2=Ay (1.62). */
  int wind_level;              /**< Yatay rüzgar: -1, 0, +1 m/s. */
  bool show_guide;             /**< Nişan öngörü yayı açık mı? */
  bool star_collected;         /**< Bu atışta en az bir yıldız toplandı mı? */
  bool stars_got[MAX_STARS];   /**< Hangi yıldızların toplandığı. */
  int stars_collected;         /**< Bu atışta toplanan yıldız adedi. */
  bool in_well;                /**< Kapsül çekim kuyusu alanına girdi mi? */
  int bounces;                 /**< Bu atıştaki zıplama sayısı (0 veya 1). */
  double bounce_x;             /**< Zıplamanın gerçekleştiği x konumu (m). */
  double bounce_scale;         /**< Zıplama sonrası dikey hız katsayısı. */
  double env_time;             /**< Hareketli hedef/kapı salınım saati (s). */
  bool endless_mode;           /**< Sonsuz rastgele görev modu etkin mi? */
  bool daily_mode;             /**< Günlük meydan okuma modu etkin mi? */
  uint32_t daily_date;         /**< Günlük meydan okuma tarihi YYYYMMDD. */
  bool daily_cleared;          /**< Güncel günlük görev tamamlandı mı? */
  int daily_best_score;        /**< Güncel günlük görev en iyi puanı. */
  Mission custom_mission;      /**< Sonsuz veya günlük modda üretilen görev. */
  uint64_t endless_seed;       /**< Deterministik sonsuz mod üreteç durumu. */
  int endless_streak;          /**< Sonsuz moddaki güncel seri. */
  int best_streak;             /**< Profildeki en iyi sonsuz seri. */
  bool dragging_aim;           /**< Fareyle nişan sürükleme etkin mi? */
  double drag_px, drag_py;     /**< Fare nişan ucunun 1200x720 tuval konumu. */
  int last_shot_score;         /**< Son isabet puanı. */
  int total_score;             /**< Profil toplam puanı. */
  bool cleared[LEVELS];        /**< Görev tamamlama durumu. */
  int best_stars[LEVELS];      /**< Görev başına en iyi yıldız [0..3]. */
  double best_error[LEVELS];   /**< Görev başına en iyi yatay hata (m), yoksa -1. */
  bool sandbox_mode;           /**< Etkileşimli Görev Atölyesi etkin mi? */
  int sandbox_tool;            /**< Etkin atölye aracı [0..5]. */
  bool sandbox_well_repel;     /**< Yeni kuyu itici mi? */
  bool sandbox_dirty;          /**< Atölye bölümü son kayıttan beri değişti mi? */
  int sandbox_notice;          /**< 0=yok, 1=kaydedildi, 2=yüklendi, 3=sıfırlandı, 4=hata. */
  Mission sandbox_mission;     /**< Kullanıcının tasarladığı özel görev. */
  double target_light;         /**< 2B görüş hattı hedef aydınlatması [0..1]. */
} Game;
/** @brief Kampanya görev tablosu. */
extern const Mission missions[LEVELS];
/** @brief Etkin görevi (kampanya, sonsuz veya günlük) döndürür. */
const Mission *active_mission(const Game *g);
/** @brief Hareketli hedef dahil anlık hedef x konumunu döndürür (m). */
double current_target(const Game *g);
/** @brief Hareketli kapı dahil anlık geçiş penceresini [out_lo, out_hi] döndürür. */
void current_gate_window(const Game *g, double *out_lo, double *out_hi);
/** @brief İlk görevi temiz deney ve varsayılan nişanla başlatır. */
Game game_start(void);
/** @brief Nişanda açıyı ve hızı, menüde seçili görevi değiştirir. */
void adjust(Game *g, int angle, int speed);
/** @brief Fırlatır, isabette sonraki göreve geçer, menüde seçili görevi açar. */
void launch(Game *g);
/** @brief Uçuş sırasında kapsülü verilen saniye kadar ilerletir. */
void advance(Game *g, double seconds);
/** @brief Hareketli hedef/kapı saatini ve uçuşu birlikte ilerletir. */
bool tick_world(Game *g, double seconds);
/** @brief Ana menüyü açar veya kapatır. Uçuş sırasında etkisizdir. */
void toggle_menu(Game *g);
/** @brief Verilen kampanya görevini temiz deney kaydıyla açar. */
void select_mission(Game *g, int level);
/** @brief Verilen tohumla çözülebilir sonsuz rastgele görev modunu başlatır. */
bool start_endless(Game *g, uint64_t seed);
/** @brief Verilen tarih (YYYYMMDD, 0=bugün) için Günlük Meydan Okumayı başlatır. */
bool start_daily(Game *g, uint32_t yyyymmdd);
/** @brief Etkileşimli Görev Atölyesini (Sandbox) açar. */
bool start_sandbox(Game *g);
/** @brief Atölye görevini varsayılan oynanabilir şablona sıfırlar. */
void sandbox_reset_default(Game *g);
/** @brief Atölye yerleştirme aracını [SB_TOOL_TARGET..SB_TOOL_AIM] seçer. */
void sandbox_set_tool(Game *g, int tool);
/** @brief Atölye kuyusunu Çekim (+) -> İtme (-) -> Kapalı arasında döndürür. */
void sandbox_toggle_well_sign(Game *g);
/** @brief Atölye görevindeki duvar, kapı, kuyu, sekme ve yıldızları temizler. */
void sandbox_clear_obstacles(Game *g);
/** @brief 1200x760 tuval tıklamasıyla etkin atölye aracını sahneye uygular. */
bool sandbox_apply_screen(Game *g, double px, double py);
/** @brief Alt atölye çubuğundaki düğme dizinini [0..10] döndürür; yoksa -1. */
int sandbox_hit_toolbar(double px, double py);
/** @brief Özel atölye görevini düz metin (YLW1) dosyasına kaydeder. */
bool game_save_sandbox_text(const Game *g, const char *path);
/** @brief Özel atölye görevini düz metin (YLW1) dosyasından yükler. */
bool game_load_sandbox_text(Game *g, const char *path);
/** @brief Mevcut görevi temiz deney kaydıyla sıfırlar. */
void reset_mission(Game *g);
/** @brief 1200x760 tuvalindeki fare konumundan açı ve hızı hesaplar. */
bool aim_from_screen(Game *g, double px, double py);
/** @brief Menüde tıklanan görev [0, LEVELS), sonsuz=LEVELS, günlük=LEVELS+1, atölye=LEVELS+2, yok=-1. */
int menu_hit_mission(double px, double py);
/** @brief Tıklama sağ paneldeki fırlat düğmesinin içindeyse true döner. */
bool launch_button_hit(double px, double py);
/** @brief Sabit hız filtresini (0 veya 8..13) ayarlar. */
void set_speed_filter(Game *g, int speed);
/** @brief Sabit hız filtresini sırayla döndürür. */
void cycle_speed_filter(Game *g);
/** @brief Türkçe ve İngilizce arasında dil değiştirir. */
void toggle_language(Game *g);
/** @brief Varsayılan ve yüksek karşıtlık paleti arasında geçiş yapar. */
void toggle_color_mode(Game *g);
/** @brief Nişan öngörü yayını açar veya kapatır. */
void toggle_guide(Game *g);
/** @brief Yerçekimi kipini Dünya, Mars ve Ay arasında döndürür. */
void cycle_gravity(Game *g);
/** @brief Yatay rüzgarı 0, +1 ve -1 m/s arasında döndürür. */
void cycle_wind(Game *g);
/** @brief Etkin yerçekimi ivmesini (m/s²) döndürür. */
double gravity_value(const Game *g);
/** @brief Son kayıtlı atışı aynı açı ve hızla tekrar oynatır. */
bool replay_last_shot(Game *g);
/** @brief Mevcut görev deney geçmişini CSV dosyasına aktarır. */
bool game_export_csv(const Game *g, const char *path);
/** @brief Profil dosyasını (YL4) kaydeder. */
bool game_save_profile(const Game *g, const char *path);
/** @brief Profil dosyasını (YL4, YL3, YL2 veya YL1) yükler; bozuksa korur. */
bool game_load_profile(Game *g, const char *path);
/** @brief Etkin hız filtresine uyan atışların örneklem ve ortalama hatasını döndürür. */
TrialStats trial_stats(const Game *g);
/** @brief Başlangıç eğimini döndürür. Birimsizdir. */
double slope(const Game *g);
/** @brief Parabolün ikinci derece katsayısını döndürür (1/m). */
double curvature(const Game *g);
/** @brief İlk yayda yatay x uzaklığındaki teorik yüksekliği döndürür (m). */
double altitude(const Game *g, double x);
/** @brief Zıplama veya çekim kuyusu dahil kapsülün x/güncel yüksekliğini döndürür. */
double capsule_altitude(const Game *g, double x);
/** @brief İlk yayda x konumundaki parabol teğet açısını radyan cinsinden döndürür. */
double tangent_angle(const Game *g, double x);
/** @brief Zıplama veya çekim kuyusu dahil kapsülün teğet açısını döndürür (rad). */
double capsule_tangent(const Game *g, double x);
/** @brief Engelsiz ilk yay uçuşunun yatay menzilini metre cinsinden döndürür. */
double range(const Game *g);
/** @brief Parabolün analitik tepe noktası ve uçuş süresi özeti. */
typedef struct {
  double t_peak;   /**< Tepe noktasına ulaşma süresi (saniye). */
  double t_flight; /**< Toplam engelsiz uçuş süresi (saniye). */
  double x_peak;   /**< Tepe noktasının yatay konumu (metre). */
  double y_peak;   /**< Tepe noktasının maksimum yüksekliği (metre). */
  double range_x;  /**< Toplam engelsiz yatay menzil (metre). */
} ParabolaAnalytics;
/** @brief Seçili açı, hız, yerçekimi ve rüzgar için parabol analitiğini hesaplar. */
ParabolaAnalytics game_parabola_analytics(const Game *g);
/** @brief İlk yayda engel, kapı veya zeminle ilk temasın x konumunu döndürür (m). */
double stop_x(const Game *g);
/** @brief Zıplama platformu dahil analitik durma konumunu hesaplar. */
void predict_trajectory(const Game *g, double *out_end, double *out_bounce_x,
                        bool *out_blocked);
/** @brief Çekim kuyusu ve sekme dahil öngörü eğrisinin noktalarını üretir. */
int predict_curve(const Game *g, double *out_x, double *out_y, int cap,
                  double *out_end_x, bool *out_blocked);
#endif
