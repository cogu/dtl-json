/*****************************************************************************
 * \file      testsuite_dtl_json_writer.c
 * \author    Conny Gustafsson
 * \date      2019-07-02
 * \brief     Unit tests for dtl_json writer
 *
 * Copyright (c) 2019-2026 Conny Gustafsson
 * SPDX-License-Identifier: MIT
 * See LICENSE in project root for full license terms.
 ******************************************************************************/

//////////////////////////////////////////////////////////////////////////////
// INCLUDES
//////////////////////////////////////////////////////////////////////////////
#include "CuTest.h"
#include "dtl_json.h"
#include "dtl_type.h"
#include "filestream.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>


//////////////////////////////////////////////////////////////////////////////
// PRIVATE FUNCTION PROTOTYPES
//////////////////////////////////////////////////////////////////////////////
static void test_json_write_true(CuTest *tc);
static void test_json_write_false(CuTest *tc);
static void test_json_write_null(CuTest *tc);
static void test_json_write_i32(CuTest *tc);
static void test_json_write_i64(CuTest *tc);
static void test_json_write_i32_list_no_indent(CuTest *tc);
static void test_json_write_i32_list_with_indent(CuTest *tc);
static void test_json_write_i32_list_inside_list_with_indent(CuTest *tc);
static void test_json_write_i32_list_inside_list_no_indent(CuTest *tc);
static void test_json_write_u32(CuTest *tc);
static void test_json_write_u32_list_no_indent(CuTest *tc);
static void test_json_write_u32_list_with_indent(CuTest *tc);
static void test_json_write_small_object_no_indent(CuTest *tc);
static void test_json_write_small_object_with_indent(CuTest *tc);
static void test_json_write_small_objects_with_indent(CuTest *tc);
static void test_json_write_string(CuTest *tc);
static void test_json_write_string_list_no_indent(CuTest *tc);
static void test_json_write_string_list_with_indent(CuTest *tc);
static void test_json_write_utf8_string_list_with_indent(CuTest *tc);
static void test_json_write_escaped_strings_and_roundtrip(CuTest *tc);
static void test_json_dump_file(CuTest *tc);
static void test_json_write_null_args(CuTest *tc);
static void test_json_write_bytearray_no_indent(CuTest *tc);
static void test_json_write_bytearray_with_indent(CuTest *tc);

//////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS
//////////////////////////////////////////////////////////////////////////////
CuSuite *testsuite_dtl_json_writer(void)
{
  CuSuite *suite = CuSuiteNew();

  SUITE_ADD_TEST(suite, test_json_write_true);
  SUITE_ADD_TEST(suite, test_json_write_false);
  SUITE_ADD_TEST(suite, test_json_write_null);
  SUITE_ADD_TEST(suite, test_json_write_i32);
  SUITE_ADD_TEST(suite, test_json_write_i64);
  SUITE_ADD_TEST(suite, test_json_write_i32_list_no_indent);
  SUITE_ADD_TEST(suite, test_json_write_i32_list_with_indent);
  SUITE_ADD_TEST(suite, test_json_write_i32_list_inside_list_with_indent);
  SUITE_ADD_TEST(suite, test_json_write_i32_list_inside_list_no_indent);
  SUITE_ADD_TEST(suite, test_json_write_u32);
  SUITE_ADD_TEST(suite, test_json_write_u32_list_no_indent);
  SUITE_ADD_TEST(suite, test_json_write_u32_list_with_indent);
  SUITE_ADD_TEST(suite, test_json_write_small_object_no_indent);
  SUITE_ADD_TEST(suite, test_json_write_small_object_with_indent);
  SUITE_ADD_TEST(suite, test_json_write_small_objects_with_indent);
  SUITE_ADD_TEST(suite, test_json_write_string);
  SUITE_ADD_TEST(suite, test_json_write_string_list_no_indent);
  SUITE_ADD_TEST(suite, test_json_write_string_list_with_indent);
  SUITE_ADD_TEST(suite, test_json_write_utf8_string_list_with_indent);
  SUITE_ADD_TEST(suite, test_json_write_escaped_strings_and_roundtrip);
  SUITE_ADD_TEST(suite, test_json_dump_file);
  SUITE_ADD_TEST(suite, test_json_write_null_args);
  SUITE_ADD_TEST(suite, test_json_write_bytearray_no_indent);
  SUITE_ADD_TEST(suite, test_json_write_bytearray_with_indent);

  return suite;
}

//////////////////////////////////////////////////////////////////////////////
// PRIVATE FUNCTIONS
//////////////////////////////////////////////////////////////////////////////
static void test_json_write_true(CuTest *tc)
{
  const int indent = 3;
  dtl_sv_t *sv;
  adt_str_t *output;

  sv = dtl_sv_make_bool(true);
  CuAssertPtrNotNull(tc, sv);
  output = dtl_json_dumps((dtl_dv_t *)sv, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "true", adt_str_cstr(output));
  dtl_sv_delete(sv);
  adt_str_delete(output);
}

static void test_json_write_false(CuTest *tc)
{
  const int indent = 3;
  dtl_sv_t *sv;
  adt_str_t *output;

  sv = dtl_sv_make_bool(false);
  CuAssertPtrNotNull(tc, sv);
  output = dtl_json_dumps((dtl_dv_t *)sv, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "false", adt_str_cstr(output));
  dtl_sv_delete(sv);
  adt_str_delete(output);
}

static void test_json_write_null(CuTest *tc)
{
  const int indent = 0;
  dtl_sv_t *sv = dtl_sv_none();
  CuAssertPtrNotNull(tc, sv);
  adt_str_t *output = dtl_json_dumps((dtl_dv_t *)sv, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "null", adt_str_cstr(output));
  dtl_dec_ref(sv);
  adt_str_delete(output);

  dtl_dv_t *dv_null = dtl_dv_null();
  CuAssertPtrNotNull(tc, dv_null);
  output = dtl_json_dumps(dv_null, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "null", adt_str_cstr(output));
  dtl_dv_delete(dv_null);
  adt_str_delete(output);
}

static void test_json_write_i32(CuTest *tc)
{
  const int indent = 3;
  dtl_sv_t *sv;
  adt_str_t *output;

  sv = dtl_sv_make_i32(-1);
  CuAssertPtrNotNull(tc, sv);
  output = dtl_json_dumps((dtl_dv_t *)sv, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "-1", adt_str_cstr(output));
  adt_str_delete(output);

  dtl_sv_set_i32(sv, 0);
  CuAssertPtrNotNull(tc, sv);
  output = dtl_json_dumps((dtl_dv_t *)sv, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "0", adt_str_cstr(output));
  adt_str_delete(output);

  dtl_sv_set_i32(sv, 1);
  CuAssertPtrNotNull(tc, sv);
  output = dtl_json_dumps((dtl_dv_t *)sv, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "1", adt_str_cstr(output));
  adt_str_delete(output);

  dtl_sv_set_i32(sv, INT32_MIN);
  CuAssertPtrNotNull(tc, sv);
  output = dtl_json_dumps((dtl_dv_t *)sv, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "-2147483648", adt_str_cstr(output));
  adt_str_delete(output);

  dtl_sv_set_i32(sv, INT32_MAX);
  CuAssertPtrNotNull(tc, sv);
  output = dtl_json_dumps((dtl_dv_t *)sv, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "2147483647", adt_str_cstr(output));
  adt_str_delete(output);

  dtl_sv_delete(sv);
}

static void test_json_write_i64(CuTest *tc)
{
  const int indent = 0;
  dtl_sv_t *sv = dtl_sv_make_i64(-2147483649LL);
  CuAssertPtrNotNull(tc, sv);
  adt_str_t *output = dtl_json_dumps((dtl_dv_t *)sv, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "-2147483649", adt_str_cstr(output));
  dtl_sv_delete(sv);
  adt_str_delete(output);

  sv = dtl_sv_make_u64(9999999999ULL);
  CuAssertPtrNotNull(tc, sv);
  output = dtl_json_dumps((dtl_dv_t *)sv, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "9999999999", adt_str_cstr(output));
  dtl_sv_delete(sv);
  adt_str_delete(output);
}

static void test_json_write_i32_list_no_indent(CuTest *tc)
{
  const int indent = 0;
  int32_t i;
  dtl_av_t *av;
  adt_str_t *output;

  av = dtl_av_new();
  CuAssertPtrNotNull(tc, av);
  for (i = 0; i < 10; i++)
  {
    dtl_sv_t *sv = dtl_sv_make_i32(i);
    CuAssertPtrNotNull(tc, sv);
    dtl_av_push(av, (dtl_dv_t *)sv, false);
  }
  output = dtl_json_dumps((dtl_dv_t *)av, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "[0, 1, 2, 3, 4, 5, 6, 7, 8, 9]", adt_str_cstr(output));
  dtl_av_delete(av);
  adt_str_delete(output);
}

static void test_json_write_i32_list_with_indent(CuTest *tc)
{
  const int indent = 3;
  int32_t i;
  dtl_av_t *av;
  adt_str_t *output;
  const char *expected = "[\n"
                         "   0,\n"
                         "   1,\n"
                         "   2,\n"
                         "   3,\n"
                         "   4,\n"
                         "   5,\n"
                         "   6,\n"
                         "   7,\n"
                         "   8,\n"
                         "   9\n"
                         "]";

  av = dtl_av_new();
  CuAssertPtrNotNull(tc, av);
  for (i = 0; i < 10; i++)
  {
    dtl_sv_t *sv = dtl_sv_make_i32(i);
    CuAssertPtrNotNull(tc, sv);
    dtl_av_push(av, (dtl_dv_t *)sv, false);
  }
  output = dtl_json_dumps((dtl_dv_t *)av, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, expected, adt_str_cstr(output));

  dtl_av_delete(av);
  adt_str_delete(output);
}

static void test_json_write_i32_list_inside_list_with_indent(CuTest *tc)
{
  const int indent = 3;
  int32_t i;
  dtl_av_t *av;
  dtl_av_t *inner_list1;
  dtl_av_t *inner_list2;
  dtl_av_t *inner_list3;
  dtl_av_t *inner_list4;
  adt_str_t *output;
  const char *expected = "[\n"
                         "   [\n"
                         "      0,\n"
                         "      1,\n"
                         "      2\n"
                         "   ],\n"
                         "   [\n"
                         "      3,\n"
                         "      4,\n"
                         "      5\n"
                         "   ],\n"
                         "   [\n"
                         "      6,\n"
                         "      7,\n"
                         "      [\n"
                         "         8,\n"
                         "         9\n"
                         "      ]\n"
                         "   ]\n"
                         "]";

  inner_list1 = dtl_av_new();
  inner_list2 = dtl_av_new();
  inner_list3 = dtl_av_new();
  inner_list4 = dtl_av_new();
  av = dtl_av_new();
  CuAssertPtrNotNull(tc, inner_list1);
  CuAssertPtrNotNull(tc, inner_list2);
  CuAssertPtrNotNull(tc, inner_list3);
  CuAssertPtrNotNull(tc, inner_list4);
  CuAssertPtrNotNull(tc, av);
  for (i = 0; i < 3; i++)
  {
    dtl_sv_t *sv = dtl_sv_make_i32(i);
    CuAssertPtrNotNull(tc, sv);
    dtl_av_push(inner_list1, (dtl_dv_t *)sv, false);
  }
  for (i = 3; i < 6; i++)
  {
    dtl_sv_t *sv = dtl_sv_make_i32(i);
    CuAssertPtrNotNull(tc, sv);
    dtl_av_push(inner_list2, (dtl_dv_t *)sv, false);
  }
  for (i = 8; i < 10; i++)
  {
    dtl_sv_t *sv = dtl_sv_make_i32(i);
    CuAssertPtrNotNull(tc, sv);
    dtl_av_push(inner_list4, (dtl_dv_t *)sv, false);
  }
  dtl_av_push(inner_list3, (dtl_dv_t *)dtl_sv_make_i32(6), false);
  dtl_av_push(inner_list3, (dtl_dv_t *)dtl_sv_make_i32(7), false);
  dtl_av_push(inner_list3, (dtl_dv_t *)inner_list4, false);
  dtl_av_push(av, (dtl_dv_t *)inner_list1, false);
  dtl_av_push(av, (dtl_dv_t *)inner_list2, false);
  dtl_av_push(av, (dtl_dv_t *)inner_list3, false);
  output = dtl_json_dumps((dtl_dv_t *)av, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, expected, adt_str_cstr(output));

  dtl_av_delete(av);
  adt_str_delete(output);
}

static void test_json_write_i32_list_inside_list_no_indent(CuTest *tc)
{
  const int indent = 0;
  int32_t i;
  dtl_av_t *av;
  dtl_av_t *inner_list1;
  dtl_av_t *inner_list2;
  dtl_av_t *inner_list3;
  dtl_av_t *inner_list4;
  adt_str_t *output;
  const char *expected = "[[0, 1, 2], [3, 4, 5], [6, 7, [8, 9]]]";

  inner_list1 = dtl_av_new();
  inner_list2 = dtl_av_new();
  inner_list3 = dtl_av_new();
  inner_list4 = dtl_av_new();
  av = dtl_av_new();
  CuAssertPtrNotNull(tc, inner_list1);
  CuAssertPtrNotNull(tc, inner_list2);
  CuAssertPtrNotNull(tc, inner_list3);
  CuAssertPtrNotNull(tc, inner_list4);
  CuAssertPtrNotNull(tc, av);
  for (i = 0; i < 3; i++)
  {
    dtl_sv_t *sv = dtl_sv_make_i32(i);
    CuAssertPtrNotNull(tc, sv);
    dtl_av_push(inner_list1, (dtl_dv_t *)sv, false);
  }
  for (i = 3; i < 6; i++)
  {
    dtl_sv_t *sv = dtl_sv_make_i32(i);
    CuAssertPtrNotNull(tc, sv);
    dtl_av_push(inner_list2, (dtl_dv_t *)sv, false);
  }
  for (i = 8; i < 10; i++)
  {
    dtl_sv_t *sv = dtl_sv_make_i32(i);
    CuAssertPtrNotNull(tc, sv);
    dtl_av_push(inner_list4, (dtl_dv_t *)sv, false);
  }
  dtl_av_push(inner_list3, (dtl_dv_t *)dtl_sv_make_i32(6), false);
  dtl_av_push(inner_list3, (dtl_dv_t *)dtl_sv_make_i32(7), false);
  dtl_av_push(inner_list3, (dtl_dv_t *)inner_list4, false);
  dtl_av_push(av, (dtl_dv_t *)inner_list1, false);
  dtl_av_push(av, (dtl_dv_t *)inner_list2, false);
  dtl_av_push(av, (dtl_dv_t *)inner_list3, false);
  output = dtl_json_dumps((dtl_dv_t *)av, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, expected, adt_str_cstr(output));

  dtl_av_delete(av);
  adt_str_delete(output);
}

static void test_json_write_u32(CuTest *tc)
{
  const int indent = 0;
  dtl_sv_t *sv;
  adt_str_t *output;

  sv = dtl_sv_make_u32(0);
  CuAssertPtrNotNull(tc, sv);
  output = dtl_json_dumps((dtl_dv_t *)sv, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "0", adt_str_cstr(output));
  adt_str_delete(output);

  dtl_sv_set_u32(sv, UINT32_MAX);
  CuAssertPtrNotNull(tc, sv);
  output = dtl_json_dumps((dtl_dv_t *)sv, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "4294967295", adt_str_cstr(output));
  adt_str_delete(output);

  dtl_dec_ref(sv);
}

static void test_json_write_u32_list_no_indent(CuTest *tc)
{
  const int indent = 0;
  int32_t i;
  dtl_av_t *av;
  adt_str_t *output;

  av = dtl_av_new();
  CuAssertPtrNotNull(tc, av);
  for (i = 0; i < 5; i++)
  {
    dtl_sv_t *sv = dtl_sv_make_u32(UINT32_MAX);
    CuAssertPtrNotNull(tc, sv);
    dtl_av_push(av, (dtl_dv_t *)sv, false);
  }
  output = dtl_json_dumps((dtl_dv_t *)av, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "[4294967295, 4294967295, 4294967295, 4294967295, 4294967295]", adt_str_cstr(output));
  dtl_av_delete(av);
  adt_str_delete(output);
}

static void test_json_write_u32_list_with_indent(CuTest *tc)
{
  const int indent = 3;
  int32_t i;
  dtl_av_t *av;
  adt_str_t *output;

  av = dtl_av_new();
  CuAssertPtrNotNull(tc, av);
  for (i = 0; i < 5; i++)
  {
    dtl_sv_t *sv = dtl_sv_make_u32(UINT32_MAX);
    CuAssertPtrNotNull(tc, sv);
    dtl_av_push(av, (dtl_dv_t *)sv, false);
  }
  output = dtl_json_dumps((dtl_dv_t *)av, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc,
    "[\n"
    "   4294967295,\n"
    "   4294967295,\n"
    "   4294967295,\n"
    "   4294967295,\n"
    "   4294967295\n"
    "]",
    adt_str_cstr(output));
  dtl_av_delete(av);
  adt_str_delete(output);
}

static void test_json_write_small_object_no_indent(CuTest *tc)
{
  const int indent = 0;
  dtl_hv_t *hv;
  adt_str_t *output;
  const char *expected = "{\"logging-enable\": true, \"port\": 5000}";

  hv = dtl_hv_new();
  CuAssertPtrNotNull(tc, hv);
  dtl_hv_set_cstr(hv, "port", (dtl_dv_t *)dtl_sv_make_i32(5000), false);
  dtl_hv_set_cstr(hv, "logging-enable", (dtl_dv_t *)dtl_sv_make_bool(true), false);
  output = dtl_json_dumps((dtl_dv_t *)hv, indent, true);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, expected, adt_str_cstr(output));

  dtl_hv_delete(hv);
  adt_str_delete(output);
}

static void test_json_write_small_object_with_indent(CuTest *tc)
{
  const int indent = 3;
  dtl_hv_t *hv;
  adt_str_t *output;
  const char *expected = "{\n"
                         "   \"logging-enable\": true,\n"
                         "   \"port\": 5000\n"
                         "}";

  hv = dtl_hv_new();
  CuAssertPtrNotNull(tc, hv);
  dtl_hv_set_cstr(hv, "port", (dtl_dv_t *)dtl_sv_make_i32(5000), false);
  dtl_hv_set_cstr(hv, "logging-enable", (dtl_dv_t *)dtl_sv_make_bool(true), false);
  output = dtl_json_dumps((dtl_dv_t *)hv, indent, true);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, expected, adt_str_cstr(output));

  dtl_hv_delete(hv);
  adt_str_delete(output);
}

static void test_json_write_small_objects_with_indent(CuTest *tc)
{
  const int indent = 3;
  dtl_hv_t *hv;
  dtl_hv_t *global;
  dtl_hv_t *server;
  adt_str_t *output;
  const char *expected = "{\n"
                         "   \"Global\": {\n"
                         "      \"KeepAliveTimeout\": 15,\n"
                         "      \"MaxClients\": 512,\n"
                         "      \"Timeout\": 300\n"
                         "   },\n"
                         "   \"ServerConfig\": {\n"
                         "      \"HostNameLookupEnable\": false,\n"
                         "      \"Port\": 80\n"
                         "   }\n"
                         "}";

  hv = dtl_hv_new();
  global = dtl_hv_new();
  server = dtl_hv_new();
  CuAssertPtrNotNull(tc, hv);
  CuAssertPtrNotNull(tc, global);
  CuAssertPtrNotNull(tc, server);
  dtl_hv_set_cstr(global, "Timeout", (dtl_dv_t *)dtl_sv_make_i32(300), false);
  dtl_hv_set_cstr(global, "MaxClients", (dtl_dv_t *)dtl_sv_make_i32(512), false);
  dtl_hv_set_cstr(global, "KeepAliveTimeout", (dtl_dv_t *)dtl_sv_make_i32(15), false);
  dtl_hv_set_cstr(server, "Port", (dtl_dv_t *)dtl_sv_make_i32(80), false);
  dtl_hv_set_cstr(server, "HostNameLookupEnable", (dtl_dv_t *)dtl_sv_make_bool(false), false);
  dtl_hv_set_cstr(hv, "Global", (dtl_dv_t *)global, false);
  dtl_hv_set_cstr(hv, "ServerConfig", (dtl_dv_t *)server, false);
  output = dtl_json_dumps((dtl_dv_t *)hv, indent, true);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, expected, adt_str_cstr(output));

  dtl_hv_delete(hv);
  adt_str_delete(output);
}

static void test_json_write_string(CuTest *tc)
{
  const int indent = 0;
  dtl_sv_t *sv;
  adt_str_t *output;
  const char *expected = "\"String Test\"";

  sv = dtl_sv_make_cstr("String Test");
  CuAssertPtrNotNull(tc, sv);

  output = dtl_json_dumps((dtl_dv_t *)sv, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, expected, adt_str_cstr(output));

  dtl_sv_delete(sv);
  adt_str_delete(output);
}

static void test_json_write_string_list_no_indent(CuTest *tc)
{
  const int indent = 0;
  dtl_av_t *av;
  adt_str_t *output;
  const char *expected = "[\"Test 1\", \"Test 2\", \"Test 3\"]";

  av = dtl_av_new();
  CuAssertPtrNotNull(tc, av);
  dtl_av_push(av, (dtl_dv_t *)dtl_sv_make_cstr("Test 1"), false);
  dtl_av_push(av, (dtl_dv_t *)dtl_sv_make_cstr("Test 2"), false);
  dtl_av_push(av, (dtl_dv_t *)dtl_sv_make_cstr("Test 3"), false);

  output = dtl_json_dumps((dtl_dv_t *)av, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, expected, adt_str_cstr(output));

  dtl_av_delete(av);
  adt_str_delete(output);
}

static void test_json_write_string_list_with_indent(CuTest *tc)
{
  const int indent = 3;
  dtl_av_t *av;
  adt_str_t *output;
  const char *expected = "[\n"
                         "   \"Test 1\",\n"
                         "   \"Test 2\",\n"
                         "   \"Test 3\"\n"
                         "]";

  av = dtl_av_new();
  CuAssertPtrNotNull(tc, av);
  dtl_av_push(av, (dtl_dv_t *)dtl_sv_make_cstr("Test 1"), false);
  dtl_av_push(av, (dtl_dv_t *)dtl_sv_make_cstr("Test 2"), false);
  dtl_av_push(av, (dtl_dv_t *)dtl_sv_make_cstr("Test 3"), false);

  output = dtl_json_dumps((dtl_dv_t *)av, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, expected, adt_str_cstr(output));

  dtl_av_delete(av);
  adt_str_delete(output);
}

static void test_json_write_utf8_string_list_with_indent(CuTest *tc)
{
  const int indent = 3;
  dtl_av_t *av;
  adt_str_t *output;
  adt_str_t *str1;
  adt_str_t *str2;
  const char *expected = "[\n"
                         "   "
                         "\"\343\201\212\343\201\257\343\202\210\343\201\206\343\201\224\343\201\226\343\201\204\343"
                         "\201\276\343\201\231\343\200\202\",\n"
                         "   \"\343\201\223\343\202\223\343\201\260\343\202\223\343\201\257\343\200\202\"\n"
                         "]";

  av = dtl_av_new();
  str1 = adt_str_new_cstr("\343\201\212\343\201\257\343\202\210\343\201\206\343\201\224\343\201\226\343\201\204\343\201"
                          "\276\343\201\231\343\200\202");
  str2 = adt_str_new_cstr("\343\201\223\343\202\223\343\201\260\343\202\223\343\201\257\343\200\202");
  CuAssertIntEquals(tc, 10, adt_str_length(str1));
  CuAssertIntEquals(tc, 6, adt_str_length(str2));
  dtl_av_push(av, (dtl_dv_t *)dtl_sv_make_str(str1), false);
  dtl_av_push(av, (dtl_dv_t *)dtl_sv_make_str(str2), false);
  adt_str_delete(str1);
  adt_str_delete(str2);

  output = dtl_json_dumps((dtl_dv_t *)av, indent, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, expected, adt_str_cstr(output));

  dtl_av_delete(av);
  adt_str_delete(output);
}

static void test_json_dump_file(CuTest *tc)
{
  const char *filename = "test_dump_file.json";
  FILE *fh = fopen(filename, "w");
  CuAssertPtrNotNull(tc, fh);

  dtl_hv_t *hv = dtl_hv_new();
  dtl_hv_set_cstr(hv, "name", (dtl_dv_t *)dtl_sv_make_cstr("dump_test"), false);
  dtl_hv_set_cstr(hv, "count", (dtl_dv_t *)dtl_sv_make_i32(10), false);

  dtl_error_t res = dtl_json_dump((dtl_dv_t *)hv, fh, 0, true);
  CuAssertIntEquals(tc, DTL_NO_ERROR, res);
  fclose(fh);
  dtl_dec_ref(hv);

  fh = fopen(filename, "r");
  CuAssertPtrNotNull(tc, fh);
  dtl_dv_t *loaded = dtl_json_load(fh);
  fclose(fh);
  remove(filename);

  CuAssertPtrNotNull(tc, loaded);
  CuAssertIntEquals(tc, DTL_DV_HASH, dtl_dv_type(loaded));
  dtl_hv_t *loaded_hv = (dtl_hv_t *)loaded;
  dtl_sv_t *name = (dtl_sv_t *)dtl_hv_get_cstr(loaded_hv, "name");
  CuAssertPtrNotNull(tc, name);
  CuAssertStrEquals(tc, "dump_test", dtl_sv_to_cstr(name, NULL));

  dtl_sv_t *count = (dtl_sv_t *)dtl_hv_get_cstr(loaded_hv, "count");
  CuAssertPtrNotNull(tc, count);
  CuAssertIntEquals(tc, 10, dtl_sv_to_i32(count, NULL));

  dtl_dec_ref(loaded);
}

static void test_json_write_null_args(CuTest *tc)
{
  CuAssertPtrEquals(tc, NULL, dtl_json_dumps(NULL, 0, false));
  CuAssertTrue(tc, dtl_json_dump(NULL, NULL, 0, false) != DTL_NO_ERROR);
}

static void test_json_write_escaped_strings_and_roundtrip(CuTest *tc)
{
  dtl_hv_t *hv = dtl_hv_new();
  CuAssertPtrNotNull(tc, hv);

   // String with quotes, backslashes, whitespace escapes, control char 0x01, and UTF-8
  const char *raw_val = "line1\nline2\t\"quoted\"\\path\r\b\f\x01Malm\xC3\xB6";
  dtl_hv_set_cstr(hv, "msg\"key\\1\n", (dtl_dv_t *)dtl_sv_make_cstr(raw_val), false);

   // Empty string value
  dtl_hv_set_cstr(hv, "empty", (dtl_dv_t *)dtl_sv_make_cstr(""), false);

   // String containing an embedded NUL byte
  adt_str_t *with_nul = adt_str_new();
  adt_str_push_code_point(with_nul, 'a');
  adt_str_push_code_point(with_nul, 0x0000u);
  adt_str_push_code_point(with_nul, 'b');
  dtl_hv_set_cstr(hv, "nul", (dtl_dv_t *)dtl_sv_make_str(with_nul), false);
  adt_str_delete(with_nul);

  adt_str_t *output = dtl_json_dumps((dtl_dv_t *)hv, 0, true);
  CuAssertPtrNotNull(tc, output);
  CuAssertIntEquals(tc, ADT_STR_ENCODING_UTF8, adt_str_getEncoding(output));
  CuAssertStrEquals(tc,
    "{\"empty\": \"\", \"msg\\\"key\\\\1\\n\": \"line1\\nline2\\t\\\"quoted\\\"\\\\path\\r\\b\\f\\u0001Malm\xC3\xB6\", "
    "\"nul\": \"a\\u0000b\"}",
    adt_str_cstr(output));

   // Round-trip back through dtl_json_loads()
  dtl_dv_t *parsed = dtl_json_loads(output);
  CuAssertPtrNotNull(tc, parsed);
  CuAssertIntEquals(tc, DTL_DV_HASH, dtl_dv_type(parsed));
  dtl_hv_t *parsed_hv = (dtl_hv_t *)parsed;

  dtl_sv_t *parsed_msg = (dtl_sv_t *)dtl_hv_get_cstr(parsed_hv, "msg\"key\\1\n");
  CuAssertPtrNotNull(tc, parsed_msg);
  CuAssertStrEquals(tc, raw_val, dtl_sv_to_cstr(parsed_msg, NULL));

  dtl_sv_t *parsed_empty = (dtl_sv_t *)dtl_hv_get_cstr(parsed_hv, "empty");
  CuAssertPtrNotNull(tc, parsed_empty);
  CuAssertStrEquals(tc, "", dtl_sv_to_cstr(parsed_empty, NULL));

  dtl_sv_t *parsed_nul = (dtl_sv_t *)dtl_hv_get_cstr(parsed_hv, "nul");
  CuAssertPtrNotNull(tc, parsed_nul);
  adt_str_t *parsed_nul_str = dtl_sv_to_str(parsed_nul, NULL);
  CuAssertPtrNotNull(tc, parsed_nul_str);
  CuAssertIntEquals(tc, 3, adt_str_size(parsed_nul_str));
  CuAssertIntEquals(tc, 'a', adt_str_data(parsed_nul_str)[0]);
  CuAssertIntEquals(tc, 0, adt_str_data(parsed_nul_str)[1]);
  CuAssertIntEquals(tc, 'b', adt_str_data(parsed_nul_str)[2]);

  adt_str_delete(parsed_nul_str);
  dtl_dec_ref(parsed);
  adt_str_delete(output);
  dtl_dec_ref(hv);
}

static void test_json_write_bytearray_no_indent(CuTest *tc)
{
  /* Empty byte array */
  adt_bytearray_t ba;
  adt_bytearray_create(&ba);
  dtl_sv_t *sv = dtl_sv_make_bytearray(&ba);
  CuAssertPtrNotNull(tc, sv);
  adt_str_t *output = dtl_json_dumps((dtl_dv_t *)sv, 0, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "[]", adt_str_cstr(output));
  adt_str_delete(output);
  dtl_sv_delete(sv);
  adt_bytearray_destroy(&ba);

  /* Non-empty byte array ("falcon" + 0x00 and 0xFF boundaries) */
  uint8_t const raw[] = {0u, 102u, 97u, 108u, 99u, 111u, 110u, 255u};
  adt_bytearray_create(&ba);
  adt_bytearray_append(&ba, raw, (uint32_t)sizeof(raw));
  sv = dtl_sv_make_bytearray(&ba);
  CuAssertPtrNotNull(tc, sv);
  output = dtl_json_dumps((dtl_dv_t *)sv, 0, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "[0, 102, 97, 108, 99, 111, 110, 255]", adt_str_cstr(output));
  adt_str_delete(output);

  /* Nested inside a JSON object */
  dtl_hv_t *hv = dtl_hv_new();
  CuAssertPtrNotNull(tc, hv);
  dtl_hv_set_cstr(hv, "payload", (dtl_dv_t *)sv, false);
  output = dtl_json_dumps((dtl_dv_t *)hv, 0, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, "{\"payload\": [0, 102, 97, 108, 99, 111, 110, 255]}", adt_str_cstr(output));

  adt_str_delete(output);
  dtl_dec_ref(hv);
  adt_bytearray_destroy(&ba);
}

static void test_json_write_bytearray_with_indent(CuTest *tc)
{
  uint8_t const raw[] = {10u, 20u, 255u};
  adt_bytearray_t ba;
  adt_bytearray_create(&ba);
  adt_bytearray_append(&ba, raw, (uint32_t)sizeof(raw));
  dtl_sv_t *sv = dtl_sv_make_bytearray(&ba);
  CuAssertPtrNotNull(tc, sv);

  const char *expected = "[\n"
                         "   10,\n"
                         "   20,\n"
                         "   255\n"
                         "]";
  adt_str_t *output = dtl_json_dumps((dtl_dv_t *)sv, 3, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, expected, adt_str_cstr(output));
  adt_str_delete(output);

  /* Also verify inside an indented object */
  dtl_hv_t *hv = dtl_hv_new();
  CuAssertPtrNotNull(tc, hv);
  dtl_hv_set_cstr(hv, "b", (dtl_dv_t *)sv, false);
  const char *expected_obj = "{\n"
                             "   \"b\": [\n"
                             "      10,\n"
                             "      20,\n"
                             "      255\n"
                             "   ]\n"
                             "}";
  output = dtl_json_dumps((dtl_dv_t *)hv, 3, false);
  CuAssertPtrNotNull(tc, output);
  CuAssertStrEquals(tc, expected_obj, adt_str_cstr(output));

  adt_str_delete(output);
  dtl_dec_ref(hv);
  adt_bytearray_destroy(&ba);
}
