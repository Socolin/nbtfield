#ifndef NBT_ASSERT_H_
# define NBT_ASSERT_H_

# ifndef NDEBUG
#  include <iostream>

#   define NBT_ASSERT(condition, message)                                       \
    do {                                                                        \
        if (! (condition)) {                                                    \
            std::cerr << "Assertion `" #condition "` failed in " << __FILE__    \
                      << " line " << __LINE__ << ": " << message << std::endl;  \
            std::exit(EXIT_FAILURE);                                            \
        }                                                                       \
    } while (false)
# else
#  define ASSERT(condition, message) do { } while (false)
# endif

#endif /*NBT_ASSERT_H_*/
