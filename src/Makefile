CXX = g++
CPPFLAGS = -I.
CXXFLAGS = -std=c++20 -Wall -Wextra -Werror
AR = ar rcs
GTEST_FLAGS = -lgtest -lgtest_main -pthread

SRC = s21_matrix_oop.cpp
OBJ = $(SRC:.cpp=.o)
LIB = s21_matrix_oop.a
HEADER = s21_matrix_oop.h

TEST = test_matrix_gtest
TEST_SRC = test_matrix_gtest.cpp
TEST_OBJ = $(TEST_SRC:.cpp=.o)

.PHONY: all clean test $(LIB)

all: $(LIB)

$(LIB): $(OBJ)
	$(AR) $@ $^

$(OBJ): %.o: %.cpp $(HEADER)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(TEST): $(TEST_OBJ) $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(GTEST_FLAGS)

$(TEST_OBJ): $(TEST_SRC) $(HEADER)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

test: $(TEST)
	./$(TEST)

clean:
	rm -f $(OBJ) $(TEST_OBJ) $(LIB) $(TEST)