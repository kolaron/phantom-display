/*
 * phantom-display - create a KDE Plasma (KWin) virtual output.
 *
 * Uses the KDE screencast protocol (zkde_screencast_unstable_v1) to ask KWin
 * for a headless virtual monitor. The output exists for as long as this
 * process runs; terminating it removes the virtual monitor.
 *
 * SPDX-License-Identifier: MIT
 */
#include <errno.h>
#include <limits.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wayland-client.h>

#include "zkde-screencast-unstable-v1-client-protocol.h"

#define DEFAULT_WIDTH 2560
#define DEFAULT_HEIGHT 1440
#define MIN_WIDTH 640
#define MIN_HEIGHT 480
#define MAX_WIDTH 7680
#define MAX_HEIGHT 4320

static struct zkde_screencast_unstable_v1 *screencast;
static struct zkde_screencast_stream_unstable_v1 *stream;
static volatile sig_atomic_t running = 1;

static void on_signal(int signum) {
  (void)signum;
  running = 0;
}

static void registry_global(void *data, struct wl_registry *registry,
                            uint32_t name, const char *interface,
                            uint32_t version) {
  (void)data;
  if (strcmp(interface, zkde_screencast_unstable_v1_interface.name) == 0) {
    /* Version 4 adds stream_virtual_output_with_description. */
    uint32_t bind_version = version < 4 ? version : 4;
    screencast = wl_registry_bind(registry, name,
                                  &zkde_screencast_unstable_v1_interface,
                                  bind_version);
  }
}

static void registry_remove(void *data, struct wl_registry *registry,
                            uint32_t name) {
  (void)data;
  (void)registry;
  (void)name;
}

static const struct wl_registry_listener registry_listener = {
    .global = registry_global,
    .global_remove = registry_remove,
};

static void stream_closed(void *data,
                          struct zkde_screencast_stream_unstable_v1 *s) {
  (void)data;
  (void)s;
  fprintf(stderr, "phantom-display: KWin closed the virtual output stream\n");
  running = 0;
}

static void stream_failed(void *data,
                          struct zkde_screencast_stream_unstable_v1 *s,
                          const char *error) {
  (void)data;
  (void)s;
  fprintf(stderr, "phantom-display: virtual output failed: %s\n", error);
  running = 0;
}

static void stream_created(void *data,
                           struct zkde_screencast_stream_unstable_v1 *s,
                           uint32_t node) {
  (void)data;
  (void)s;
  printf("phantom-display: PipeWire node %u\n", node);
  fflush(stdout);
}

static void stream_serial(void *data,
                          struct zkde_screencast_stream_unstable_v1 *s,
                          uint32_t high, uint32_t low) {
  (void)data;
  (void)s;
  (void)high;
  (void)low;
}

static const struct zkde_screencast_stream_unstable_v1_listener
    stream_listener = {
        .closed = stream_closed,
        .created = stream_created,
        .failed = stream_failed,
        .serial = stream_serial,
};

static int parse_dimension(const char *text, int *out) {
  char *end = NULL;
  long value;

  errno = 0;
  value = strtol(text, &end, 10);
  if (errno != 0 || end == text || *end != '\0' || value < 0 ||
      value > INT_MAX) {
    return -1;
  }
  *out = (int)value;
  return 0;
}

static void usage(const char *program) {
  fprintf(stderr,
          "Usage: %s [width height]\n"
          "  Creates a KWin virtual output that exists while this process "
          "runs.\n"
          "  Defaults to %dx%d. Press Ctrl-C to remove it.\n",
          program, DEFAULT_WIDTH, DEFAULT_HEIGHT);
}

int main(int argc, char **argv) {
  int width = DEFAULT_WIDTH;
  int height = DEFAULT_HEIGHT;
  struct wl_display *display;
  struct wl_registry *registry;

  if (argc == 2 &&
      (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)) {
    usage(argv[0]);
    return 0;
  }
  if (argc == 3) {
    if (parse_dimension(argv[1], &width) != 0 ||
        parse_dimension(argv[2], &height) != 0) {
      fprintf(stderr, "phantom-display: width and height must be integers\n");
      return 2;
    }
  } else if (argc != 1) {
    usage(argv[0]);
    return 2;
  }

  if (width < MIN_WIDTH || height < MIN_HEIGHT || width > MAX_WIDTH ||
      height > MAX_HEIGHT) {
    fprintf(stderr,
            "phantom-display: resolution must be between %dx%d and %dx%d\n",
            MIN_WIDTH, MIN_HEIGHT, MAX_WIDTH, MAX_HEIGHT);
    return 2;
  }

  display = wl_display_connect(NULL);
  if (!display) {
    fprintf(stderr, "phantom-display: cannot connect to Wayland: %s\n",
            strerror(errno));
    return 1;
  }

  registry = wl_display_get_registry(display);
  wl_registry_add_listener(registry, &registry_listener, NULL);
  if (wl_display_roundtrip(display) < 0 || !screencast) {
    fprintf(stderr,
            "phantom-display: KWin screencast protocol unavailable or not "
            "permitted\n");
    wl_display_disconnect(display);
    return 1;
  }

  stream = zkde_screencast_unstable_v1_stream_virtual_output_with_description(
      screencast, "Sunshine", "Phantom Display", width, height,
      wl_fixed_from_int(1), ZKDE_SCREENCAST_UNSTABLE_V1_POINTER_EMBEDDED);
  zkde_screencast_stream_unstable_v1_add_listener(stream, &stream_listener,
                                                  NULL);
  if (wl_display_roundtrip(display) < 0) {
    fprintf(stderr, "phantom-display: failed to request virtual output\n");
    return 1;
  }

  printf("phantom-display: %dx%d virtual output active\n", width, height);
  fflush(stdout);

  signal(SIGINT, on_signal);
  signal(SIGTERM, on_signal);
  signal(SIGHUP, on_signal);

  while (running && wl_display_dispatch(display) >= 0) {
  }

  zkde_screencast_stream_unstable_v1_close(stream);
  zkde_screencast_unstable_v1_destroy(screencast);
  wl_registry_destroy(registry);
  wl_display_disconnect(display);
  return 0;
}
