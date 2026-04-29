#include <stdio.h>
#include <string.h>
#include "malloc.h"

/* Codes couleur ANSI */
#define COLOR_RESET    "\033[0m"
#define COLOR_GREEN    "\033[32m"
#define COLOR_RED      "\033[31m"
#define COLOR_BLUE     "\033[34m"
#define COLOR_YELLOW   "\033[33m"
#define COLOR_CYAN     "\033[36m"
#define COLOR_BOLD     "\033[1m"

static int  g_tests_passed = 0;
static int  g_tests_total = 0;

#define TEST(label, condition) do { \
    g_tests_total++; \
    if (condition) { \
        printf("  " COLOR_GREEN "[OK]" COLOR_RESET " %s\n", label); \
        g_tests_passed++; \
    } else { \
        printf("  " COLOR_RED "[KO]" COLOR_RESET " %s\n", label); \
    } \
} while(0)

/* ── TINY ───────────────────────────────────────────── */
static void test_tiny(void)
{
    printf("\n" COLOR_CYAN "=== TINY (1 - %d bytes) ===" COLOR_RESET "\n", TINY_MAX);

    void *p1 = malloc(1);
    TEST("malloc(1) non NULL",         p1 != NULL);

    void *p2 = malloc(TINY_MAX);
    TEST("malloc(TINY_MAX) non NULL",  p2 != NULL);
    TEST("p1 != p2",                   p1 != p2);

    // écriture / lecture
    memset(p1, 0xAA, 1);
    TEST("écriture 1 byte OK",         *(unsigned char *)p1 == 0xAA);

    char *str = malloc(16);
    TEST("malloc(16) non NULL",        str != NULL);
    strcpy(str, "hello malloc");
    TEST("strcpy + strcmp OK",         strcmp(str, "hello malloc") == 0);

    // alignement : l'adresse doit être multiple de 16
    TEST("p1 aligné 16",               (unsigned long)p1 % 16 == 0);
    TEST("p2 aligné 16",               (unsigned long)p2 % 16 == 0);
    TEST("str aligné 16",              (unsigned long)str % 16 == 0);

    free(p1);
    free(p2);
    free(str);
}

/* ── SMALL ──────────────────────────────────────────── */
static void test_small(void)
{
    printf("\n" COLOR_CYAN "=== SMALL (%d - %d bytes) ===" COLOR_RESET "\n", TINY_MAX + 1, SMALL_MAX);

    void *p1 = malloc(TINY_MAX + 1);
    TEST("malloc(TINY_MAX+1) non NULL", p1 != NULL);

    void *p2 = malloc(SMALL_MAX);
    TEST("malloc(SMALL_MAX) non NULL",  p2 != NULL);
    TEST("p1 != p2",                    p1 != p2);
    TEST("p1 aligné 16",                (unsigned long)p1 % 16 == 0);
    TEST("p2 aligné 16",                (unsigned long)p2 % 16 == 0);

    memset(p1, 0xBB, TINY_MAX + 1);
    TEST("memset SMALL OK",             *(unsigned char *)p1 == 0xBB);

    free(p1);
    free(p2);
}

/* ── LARGE ──────────────────────────────────────────── */
static void test_large(void)
{
    printf("\n" COLOR_CYAN "=== LARGE (> %d bytes) ===" COLOR_RESET "\n", SMALL_MAX);

    void *p1 = malloc(SMALL_MAX + 1);
    TEST("malloc(SMALL_MAX+1) non NULL", p1 != NULL);

    void *p2 = malloc(1024 * 1024);
    TEST("malloc(1MB) non NULL",         p2 != NULL);
    TEST("p1 != p2",                     p1 != p2);
    TEST("p1 aligné 16",                 (unsigned long)p1 % 16 == 0);

    memset(p2, 0xCC, 1024 * 1024);
    TEST("memset 1MB OK",                *(unsigned char *)p2 == 0xCC);

    free(p1);
    free(p2);
}

/* ── FREE ───────────────────────────────────────────── */
static void test_free(void)
{
    printf("\n" COLOR_CYAN "=== FREE ===" COLOR_RESET "\n");

    // free(NULL) ne doit pas crasher
    free(NULL);
    TEST("free(NULL) sans crash", 1);

    // allouer, libérer, réallouer au même endroit (bloc réutilisé)
    void *p1 = malloc(32);
    free(p1);
    void *p2 = malloc(32);
    TEST("bloc réutilisé après free", p1 == p2);

    free(p2);
}

/* ── STRESS ─────────────────────────────────────────── */
static void test_stress(void)
{
    printf("\n" COLOR_CYAN "=== STRESS (200 allocs) ===" COLOR_RESET "\n");

    void *ptrs[200];
    int   ok = 1;

    for (int i = 0; i < 200; i++)
    {
        ptrs[i] = malloc((i % 128) + 1);
        if (!ptrs[i]) { ok = 0; break; }
        memset(ptrs[i], i & 0xFF, (i % 128) + 1);
    }
    TEST("200 allocs sans NULL", ok);

    // vérifier que les données ne se chevauchent pas
    int overlap = 0;
    for (int i = 0; i < 200 && !overlap; i++)
        if (*(unsigned char *)ptrs[i] != (unsigned char)(i & 0xFF))
            overlap = 1;
    TEST("pas de corruption entre allocs", !overlap);

    for (int i = 0; i < 200; i++)
        free(ptrs[i]);
    TEST("200 free sans crash", 1);
}

/* ── MALLOC(0) ──────────────────────────────────────── */
static void test_edge_cases(void)
{
    printf("\n" COLOR_CYAN "=== CAS LIMITES ===" COLOR_RESET "\n");

    void *p = malloc(0);
    TEST("malloc(0) retourne NULL", p == NULL);
}

/* ── REALLOC ────────────────────────────────────────── */
static void test_realloc(void)
{
    printf("\n" COLOR_CYAN "=== REALLOC ===" COLOR_RESET "\n");

    // Cas 1: realloc(NULL, size) devrait être comme malloc
    char *p1 = (char *)realloc(NULL, 32);
    TEST("realloc(NULL, 32) non NULL",      p1 != NULL);
    TEST("realloc(NULL, 32) aligné 16",     (unsigned long)p1 % 16 == 0);

    // Cas 2: copier des données et vérifier
    strcpy(p1, "initial");
    TEST("strcpy dans realloc OK",          strcmp(p1, "initial") == 0);

    // Cas 3: realloc croissant (petit -> grand)
    char *p2 = (char *)realloc(p1, 128);
    TEST("realloc croissant non NULL",      p2 != NULL);
    TEST("realloc croissant aligné 16",     (unsigned long)p2 % 16 == 0);
    TEST("données préservées après grow",   strcmp(p2, "initial") == 0);
    strcpy(p2 + 8, "extended");

    // Cas 4: realloc décroissant (grand -> petit)
    char *p3 = (char *)realloc(p2, 16);
    TEST("realloc décroissant non NULL",    p3 != NULL);
    TEST("realloc décroissant aligné 16",   (unsigned long)p3 % 16 == 0);

    // Cas 5: realloc(ptr, 0) devrait être comme free
    void *p4 = malloc(64);
    strcpy((char *)p4, "to_free");
    void *p5 = realloc(p4, 0);
    TEST("realloc(ptr, 0) retourne NULL",   p5 == NULL);

    // Cas 6: realloc en TINY zone
    char *p6 = (char *)malloc(16);
    strcpy(p6, "tiny");
    char *p7 = (char *)realloc(p6, 64);
    TEST("realloc TINY->SMALL non NULL",    p7 != NULL);
    TEST("données TINY->SMALL preservées",  strcmp(p7, "tiny") == 0);
    free(p7);

    // Cas 7: realloc en SMALL zone
    char *p8 = (char *)malloc(256);
    strcpy(p8, "small");
    char *p9 = (char *)realloc(p8, 2048);
    TEST("realloc SMALL->LARGE non NULL",   p9 != NULL);
    TEST("données SMALL->LARGE preservées", strcmp(p9, "small") == 0);
    free(p9);

    // Cas 8: realloc même size
    char *p10 = (char *)malloc(32);
    strcpy(p10, "samesize");
    char *p11 = (char *)realloc(p10, 32);
    TEST("realloc même size non NULL",      p11 != NULL);
    TEST("realloc même size retourne ptr",  p10 == p11);
    TEST("données intactes même size",      strcmp(p11, "samesize") == 0);
    free(p11);

    // Cas 9: Stress test realloc
    char *p12 = (char *)malloc(1);
    int ok = 1;
    for (int i = 2; i <= 256; i *= 2) {
        char *p_new = (char *)realloc(p12, i);
        if (!p_new) {
            ok = 0;
            break;
        }
        p12 = p_new;
        memset(p12, 0x42, i);
    }
    TEST("stress realloc croissant",        ok);
    if (p12)
        free(p12);

    // Cas 10: realloc(ptr, 0) après avoir grandi
    char *p13 = (char *)malloc(16);
    strcpy(p13, "grow");
    char *p14 = (char *)realloc(p13, 256);
    void *p15 = realloc(p14, 0);
    TEST("realloc(grown_ptr, 0) OK",        p15 == NULL);

    // Nettoyage
    free(p3);
}


int main(void)
{
    printf("\n" COLOR_BOLD COLOR_BLUE "╔══════════════════════════════╗" COLOR_RESET);
    printf("\n" COLOR_BOLD COLOR_BLUE "║  Tests malloc custom (ft_m)  ║" COLOR_RESET);
    printf("\n" COLOR_BOLD COLOR_BLUE "╚══════════════════════════════╝" COLOR_RESET "\n");

    test_edge_cases();
    test_tiny();
    test_small();
    test_large();
    test_free();
    test_realloc();
    test_stress();

    printf("\n" COLOR_BOLD "──────────────────────────────" COLOR_RESET "\n");
    if (g_tests_passed == g_tests_total) {
        printf(COLOR_GREEN COLOR_BOLD "✓ Résultat : %d / %d tests passés" COLOR_RESET "\n",
               g_tests_passed, g_tests_total);
    } else {
        printf(COLOR_RED COLOR_BOLD "✗ Résultat : %d / %d tests passés" COLOR_RESET "\n",
               g_tests_passed, g_tests_total);
    }

    show_alloc_mem();

    return (g_tests_passed == g_tests_total ? 0 : 1);
}