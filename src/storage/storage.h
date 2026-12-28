#ifndef YORUNGE_STORAGE_H
#define YORUNGE_STORAGE_H
#include "game.h"
#include <stdbool.h>

/** @file storage.h
 * @brief mathot MtSave ile sürümlü/bütünlük doğrulamalı profil ve atölye
 * görevi kalıcılığı ile MtLight2 2B görüş hattı aydınlatma hesabı.
 */

/** @brief Oyuncu profilini mathot MtSave (sağlama toplamlı) dosyasına yazar. */
bool storage_save_profile(const Game *g, const char *path);

/** @brief Profili MtSave dosyasından yükler; bozuk dosyada g değişmez. */
bool storage_load_profile(Game *g, const char *path);

/** @brief Özel atölye görevini mathot MtSave dosyasına yazar. */
bool storage_save_sandbox(const Game *g, const char *path);

/** @brief Özel atölye görevini MtSave dosyasından yükler; bozuksa g değişmez. */
bool storage_load_sandbox(Game *g, const char *path);

/** @brief MtLight2 ve MtOccluder2 ile hedefin görüş hattı aydınlatmasını [0..1]
 * hesaplar. */
double storage_compute_target_light(const Game *g);
#endif
