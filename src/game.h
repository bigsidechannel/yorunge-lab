#ifndef YORUNGE_GAME_H
#define YORUNGE_GAME_H
#include <stdbool.h>
/** @file game.h
 * @brief Parabolik uçuş matematiği, 6 görev, yörünge kapısı, yıldız ve deney geçmişi.
 * @details Tüm uzunluklar metre, hızlar m/s, açılar derece, yerçekimi m/s²
 * cinsindendir.
 */
enum {
  LEVELS = 6,   /**< Kampanya görev sayısı. */
  HISTORY = 12, /**< Grafikte saklanan en son atış sayısı. */
};
/** @brief Bir görevin sabit coğrafyası, kapısı, bonus yıldızı ve varsayılan ortamı. */
typedef struct {
  const char *name;     /**< Türkçe görev adı. */
  const char *name_en;  /**< İngilizce görev adı. */
  double target;        /**< Hedef merkezi x konumu (m). */
  double radius;        /**< İsabet yarıçapı (m). */
  double wall;          /**< Alt engel x konumu (m); 0 ise engel yok. */
  double height;        /**< Alt engel yüksekliği (m). */
  double gate_x;        /**< Yörünge kapısı x konumu (m); 0 ise kapı yok. */
  double gate_lo;       /**< Kapı alt geçiş yüksekliği (m). */
  double gate_hi;       /**< Kapı üst geçiş yüksekliği (m). */
  double star_x;        /**< Bonus enerji yıldızı x konumu (m); 0 ise yok. */
  double star_y;        /**< Bonus enerji yıldızı y konumu (m). */
  int default_gravity;  /**< Görev varsayılan yerçekimi: 0=Dünya, 1=Mars, 2=Ay. */
  int default_wind;     /**< Görev varsayılan rüzgarı: -1, 0, +1 m/s. */
} Mission;
/** @brief Oyunun ayrık durumları. */
typedef enum {
  AIM,      /**< Nişan alma; açı ve hız ayarlanır. */
  FLIGHT,   /**< Kapsül parabol üzerinde ilerler. */
  MISS,     /**< Hedef dışında zemine indi. */
  BLOCKED,  /**< Engel veya yörünge kapısı sütununa çarptı. */
  HIT,      /**< İniş bölgesine isabet etti. */
  COMPLETE, /**< Tüm görevler tamamlandı. */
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
  int level;                   /**< Etkin görev dizini [0, LEVELS). */
  int angle;                   /**< Seçili açı [20, 70] derece. */
  int speed;                   /**< Seçili hız [8, 13] m/s. */
  double x;                    /**< Kapsülün yatay konumu (m). */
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
  bool star_collected;         /**< Bu atışta bonus yıldız toplandı mı? */
  int last_shot_score;         /**< Son isabet puanı. */
  int total_score;             /**< Profil toplam puanı. */
  bool cleared[LEVELS];        /**< Görev tamamlama durumu. */
  int best_stars[LEVELS];      /**< Görev başına en iyi yıldız [0..3]. */
  double best_error[LEVELS];   /**< Görev başına en iyi yatay hata (m), yoksa -1. */
} Game;
/** @brief Kampanya görev tablosu. */
extern const Mission missions[LEVELS];
/** @brief İlk görevi temiz deney ve varsayılan nişanla başlatır. */
Game game_start(void);
/** @brief Nişanda açıyı ve hızı, menüde seçili görevi değiştirir. */
void adjust(Game *g, int angle, int speed);
/** @brief Fırlatır, isabette sonraki göreve geçer, menüde seçili görevi açar. */
void launch(Game *g);
/** @brief Uçuş sırasında kapsülü verilen saniye kadar ilerletir. */
void advance(Game *g, double seconds);
/** @brief Ana menüyü açar veya kapatır. Uçuş sırasında etkisizdir. */
void toggle_menu(Game *g);
/** @brief Verilen görevi temiz deney kaydı ve görev ortamıyla açar. */
void select_mission(Game *g, int level);
/** @brief Mevcut görevi temiz deney kaydıyla sıfırlar. */
void reset_mission(Game *g);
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
/** @brief Dil, erişilebilirlik, yıldız, puan ve görev ilerlemesini kaydeder. */
bool game_save_profile(const Game *g, const char *path);
/** @brief Profil dosyasını (YL2 veya eski YL1) yükler; bozuksa durumu korur. */
bool game_load_profile(Game *g, const char *path);
/** @brief Etkin hız filtresine uyan atışların örneklem ve ortalama hatasını döndürür. */
TrialStats trial_stats(const Game *g);
/** @brief Başlangıç eğimini döndürür. Birimsizdir. */
double slope(const Game *g);
/** @brief Parabolün ikinci derece katsayısını döndürür (1/m). */
double curvature(const Game *g);
/** @brief Yatay x uzaklığındaki teorik yüksekliği döndürür (m). */
double altitude(const Game *g, double x);
/** @brief Yatay x konumundaki parabol teğet açısını radyan cinsinden döndürür. */
double tangent_angle(const Game *g, double x);
/** @brief Engelsiz uçuşun yatay menzilini metre cinsinden döndürür. */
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
/** @brief Engel, yörünge kapısı veya zeminle ilk temasın yatay konumunu döndürür (m). */
double stop_x(const Game *g);
#endif
