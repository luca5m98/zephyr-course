/*
 * Ring Buffer Module - Homework Test Skeleton
 *
 * test_fresh_state is provided as a worked example. Fill in the remaining
 * 7 ZTEST bodies according to TEST_SPEC.md. Stubs call ztest_test_skip()
 * so the binary builds and runs cleanly before each test is implemented.
 *
 * Run:
 * west twister -T tests/ring_buf -p native_sim
 */

#include <zephyr/ztest.h>
#include <errno.h>

#include "ring_buf.h"

/*
 * Shared before hook: every suite reinitialises the ring buffer with a
 * capacity of 4 so tests start from a clean, known state. Capacity 4 is
 * enough to exercise FIFO order (push 1, 2, 3) and overflow (full at 4).
 */
static void before(void *f)
{
	ARG_UNUSED(f);
	rb_init(4);
}

/*
 * ============================================================================
 * Test Suite: ring_buf_init
 *
 * Initial state and re-initialization behaviour.
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_init, NULL, NULL, before, NULL, NULL);

/* PROVIDED — study this test before writing the rest. */
ZTEST(ring_buf_init, test_fresh_state)
{
	zassert_true(rb_is_empty(), "Fresh buffer must be empty");
	zassert_equal(rb_count(), 0, "Fresh buffer count must be 0");
}

ZTEST(ring_buf_init, test_reinit_clears_state)
{
	/* Push a value, call rb_init(4) again, then verify the buffer is empty and count is 0. */
	rb_push(42);
	rb_init(4);
	
	zassert_true(rb_is_empty(), "Buffer must be empty after reinit");
	zassert_equal(rb_count(), 0, "Count must be 0 after reinit");
}

/*
 * ============================================================================
 * Test Suite: ring_buf_push_pop
 *
 * Single push/pop round-trip, FIFO order, full error path.
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_push_pop, NULL, NULL, before, NULL, NULL);

ZTEST(ring_buf_push_pop, test_single_push_pop)
{
	/* rb_push(42), rb_pop(&v) -> v == 42, buffer empty after. */
	int v;
	
	zassert_equal(rb_push(42), 0, "Push failed");
	zassert_equal(rb_pop(&v), 0, "Pop failed");
	zassert_equal(v, 42, "Popped value is incorrect");
	zassert_true(rb_is_empty(), "Buffer should be empty after single pop");
}

ZTEST(ring_buf_push_pop, test_fifo_order)
{
	/* rb_push(1), rb_push(2), rb_push(3); pop three times and verify the values come out as 1, 2, 3 in that order. */
	int v;
	
	rb_push(1);
	rb_push(2);
	rb_push(3);
	
	rb_pop(&v);
	zassert_equal(v, 1, "First popped value must be 1");
	
	rb_pop(&v);
	zassert_equal(v, 2, "Second popped value must be 2");
	
	rb_pop(&v);
	zassert_equal(v, 3, "Third popped value must be 3");
}

ZTEST(ring_buf_push_pop, test_push_full_returns_enospc)
{
	/* Fill the buffer to its capacity of 4, then push one more value -> -ENOSPC. */
	rb_push(10);
	rb_push(20);
	rb_push(30);
	rb_push(40);
	
	zassert_equal(rb_push(50), -ENOSPC, "Push to full buffer must return -ENOSPC");
}

/*
 * ============================================================================
 * Test Suite: ring_buf_boundaries
 *
 * Peek semantics and NULL-pointer boundary conditions.
 * ============================================================================
 */
ZTEST_SUITE(ring_buf_boundaries, NULL, NULL, before, NULL, NULL);

ZTEST(ring_buf_boundaries, test_peek_does_not_consume)
{
	/* rb_push(7); rb_peek(&v) -> v == 7; rb_peek(&v) again -> v == 7; rb_count() still == 1. */
	int v;
	
	rb_push(7);
	
	zassert_equal(rb_peek(&v), 0, "First peek failed");
	zassert_equal(v, 7, "First peeked value must be 7");
	
	zassert_equal(rb_peek(&v), 0, "Second peek failed");
	zassert_equal(v, 7, "Second peeked value must be 7");
	
	zassert_equal(rb_count(), 1, "Count must remain 1 after peeking");
}

ZTEST(ring_buf_boundaries, test_pop_null_returns_einval)
{
	/* rb_pop(NULL) -> -EINVAL. */
	zassert_equal(rb_pop(NULL), -EINVAL, "Pop with NULL pointer must return -EINVAL");
}

ZTEST(ring_buf_boundaries, test_is_full_after_fill)
{
	/* push 4 values -> rb_is_full() == true, rb_count() == 4. */
	rb_push(100);
	rb_push(200);
	rb_push(300);
	rb_push(400);
	
	zassert_true(rb_is_full(), "Buffer must be full");
	zassert_equal(rb_count(), 4, "Count must be exactly 4");
}