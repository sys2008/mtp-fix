/*
 * ns-unshare - run a program in a private mount namespace.
 *
 * Used by the Youdao X7 Pro /userdisk fixes:
 *  - apt.sh enters a private mount namespace before mounting the Debian
 *    chroot's bind mounts, so those mounts do not propagate back to the host
 *    /userdisk mount tree.
 *  - mtp-server enters a private mount namespace and masks /userdisk/debian
 *    with an empty tmpfs, avoiding recursive bind-mount/symlink loops while
 *    scanning /userdisk for MTP.
 */
#define _GNU_SOURCE
#include <errno.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mount.h>
#include <unistd.h>

static void die(const char *what)
{
	fprintf(stderr, "ns-unshare: %s: %s\n", what, strerror(errno));
	exit(125);
}

static void usage(FILE *out)
{
	fprintf(out,
		"Usage: ns-unshare [--mask-debian] [--] PROGRAM [ARGS...]\n"
		"Runs PROGRAM in a new private mount namespace.\n"
		"  --mask-debian  mount an empty tmpfs over /userdisk/debian\n");
}

int main(int argc, char **argv)
{
	int mask_debian = 0;
	int i = 1;

	while (i < argc) {
		if (!strcmp(argv[i], "--mask-debian")) {
			mask_debian = 1;
			i++;
		} else if (!strcmp(argv[i], "--")) {
			i++;
			break;
		} else if (!strcmp(argv[i], "-h") || !strcmp(argv[i], "--help")) {
			usage(stdout);
			return 0;
		} else {
			break;
		}
	}

	if (i >= argc) {
		usage(stderr);
		return 2;
	}

	if (unshare(CLONE_NEWNS) < 0)
		die("unshare(CLONE_NEWNS)");
	if (mount(NULL, "/", NULL, MS_REC | MS_PRIVATE, NULL) < 0)
		die("make / mount tree private");
	if (mask_debian) {
		if (mount("tmpfs", "/userdisk/debian", "tmpfs",
			  MS_NOSUID | MS_NODEV | MS_NOEXEC,
			  "size=4096,mode=000") < 0)
			die("mask /userdisk/debian");
	}

	execvp(argv[i], &argv[i]);
	die("exec");
}
