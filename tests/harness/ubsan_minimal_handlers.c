/**
 * @file ubsan_minimal_handlers.c
 * @brief Gestionnaires du mode « runtime minimal » d'UndefinedBehaviorSanitizer (build
 * windows-x86-ubsan).
 *
 * clang n'a pas de runtime UBSan 32 bits sur ce poste ; avec -fsanitize-minimal-runtime, chaque
 * comportement indéfini appelle une fonction __ubsan_handle_<contrôle>_minimal, fournie ici :
 * chaque couple (contrôle, adresse) est noté une fois dans le fichier FT_UBSAN_LOG (ubsan.log par
 * défaut), puis le jeu continue. L'adresse se traduit en ligne de source avec llvm-symbolizer.
 * Les noms __ubsan_handle_* sont imposés par clang.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define FT_UBSAN_REPORT_COUNT_MAX 4096

/** Un défaut déjà noté. */
typedef struct FtUbsanReport {
    const char *check_name;
    uintptr_t caller_address;
} FtUbsanReport;

static FtUbsanReport s_reports[FT_UBSAN_REPORT_COUNT_MAX];
static int s_report_count;

/**
 * @brief Note un défaut signalé par UBSan dans le fichier du rapport, une seule fois par endroit.
 * @param check_name Genre du défaut.
 * @param caller_address Adresse du code fautif.
 */
static void record_report(const char *check_name, uintptr_t caller_address)
{
    const char *path;
    FILE *file;

    for (int index = 0; index < s_report_count; ++index) {
        if (s_reports[index].caller_address == caller_address &&
            s_reports[index].check_name == check_name) {
            return;
        }
    }
    if (s_report_count == FT_UBSAN_REPORT_COUNT_MAX) {
        return;
    }
    s_reports[s_report_count++] = (FtUbsanReport){check_name, caller_address};
    path = getenv("FT_UBSAN_LOG");
    file = fopen(path != NULL && path[0] != '\0' ? path : "ubsan.log", "a");
    if (file != NULL) {
        fprintf(file, "%s 0x%08lx\n", check_name, (unsigned long)caller_address);
        fclose(file);
    }
}

/* Une paire de gestionnaires par contrôle : la variante qui continue et celle qui arrête. */
#define FT_UBSAN_HANDLER(check)                                                                \
    void __ubsan_handle_##check##_minimal(void);                                               \
    void __ubsan_handle_##check##_minimal(void)                                                \
    {                                                                                          \
        record_report(#check, (uintptr_t)__builtin_return_address(0));                         \
    }                                                                                          \
    void __ubsan_handle_##check##_minimal_abort(void);                                         \
    void __ubsan_handle_##check##_minimal_abort(void)                                          \
    {                                                                                          \
        record_report(#check, (uintptr_t)__builtin_return_address(0));                         \
        abort();                                                                               \
    }

FT_UBSAN_HANDLER(type_mismatch)
FT_UBSAN_HANDLER(alignment_assumption)
FT_UBSAN_HANDLER(add_overflow)
FT_UBSAN_HANDLER(sub_overflow)
FT_UBSAN_HANDLER(mul_overflow)
FT_UBSAN_HANDLER(negate_overflow)
FT_UBSAN_HANDLER(divrem_overflow)
FT_UBSAN_HANDLER(shift_out_of_bounds)
FT_UBSAN_HANDLER(out_of_bounds)
FT_UBSAN_HANDLER(local_out_of_bounds)
FT_UBSAN_HANDLER(builtin_unreachable)
FT_UBSAN_HANDLER(missing_return)
FT_UBSAN_HANDLER(vla_bound_not_positive)
FT_UBSAN_HANDLER(float_cast_overflow)
FT_UBSAN_HANDLER(load_invalid_value)
FT_UBSAN_HANDLER(invalid_builtin)
FT_UBSAN_HANDLER(implicit_conversion)
FT_UBSAN_HANDLER(nonnull_arg)
FT_UBSAN_HANDLER(nonnull_return)
FT_UBSAN_HANDLER(nullability_arg)
FT_UBSAN_HANDLER(nullability_return)
FT_UBSAN_HANDLER(pointer_overflow)
FT_UBSAN_HANDLER(function_type_mismatch)
