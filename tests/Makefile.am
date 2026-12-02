TESTS = check_queue check_int64 #check_checkpoint
check_PROGRAMS = check_queue check_int64 #check_checkpoint

check_queue_SOURCES = check_queue.c $(top_srcdir)/libcircle/libcircle.h
check_queue_CFLAGS = -I$(top_srcdir)/libcircle/ @CHECK_CFLAGS@
check_queue_LDADD = $(top_builddir)/libcircle.la @CHECK_LIBS@

check_int64_SOURCES = check_int64.c $(top_srcdir)/libcircle/libcircle.h
check_int64_CFLAGS = -I$(top_srcdir)/libcircle/ @CHECK_CFLAGS@ $(MPI_CFLAGS)
check_int64_LDADD = $(top_builddir)/libcircle.la @CHECK_LIBS@ $(MPI_CLDFLAGS)

#check_checkpoint_SOURCES = check_checkpoint.c $(top_srcdir)/libcircle.h
#check_checkpoint_CFLAGS = -I$(top_srcdir)/libcircle/ @CHECK_CFLAGS@
#check_checkpoint_LDADD = $(top_builddir)/libcircle.la @CHECK_LIBS@
