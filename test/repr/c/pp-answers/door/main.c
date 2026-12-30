/* A building's log. A message without details leaves the place out of its line, but the place is still read, and here it is wrong. */
enum level { NOTICE, ALARM };
void say(enum level level, ...);
#define ROOM(floor, number) (100 * (floor) + (number))
#define LOG(level, place, ...) say(level __VA_OPT__(, place, __VA_ARGS__))
void night(void)
{
  LOG(NOTICE, ROOM(2, 14), "window open");
  LOG(NOTICE, ROOM(3, 1));
  LOG(ALARM, ROOM(3, 1, east));
}
