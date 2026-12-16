
#ifndef H_XTREE_TYPE
#define H_XTREE_TYPE

/* ****************************************************************************
 * A single `xtree_type_t` instance stores multiple type definitions, all of
 * type `xtree_type_def_t`.
 */
typedef struct xtree_type_t xtree_type_t;

#ifdef __cplusplus
extern "C" {
#endif

  xtree_type_t *xtree_type_new (const unsigned char *name);
  void xtree_type_free (xtree_type_t **tt);

  void xtree_type_dump (const xtree_type_t *, FILE *outf);

#ifdef __cplusplus
};
#endif


#endif


