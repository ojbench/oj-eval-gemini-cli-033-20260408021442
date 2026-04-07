CXX = g++
CXXFLAGS = -O2 -std=c++14

SRCS = $(wildcard *.cpp)
OBJS = $(SRCS:.cpp=.o)

code: $(OBJS)
	@if [ -z "$(SRCS)" ]; then \
		echo "int main() { return 0; }" > dummy.cpp; \
		$(CXX) $(CXXFLAGS) dummy.cpp -o $@; \
		rm dummy.cpp; \
	else \
		$(CXX) $(CXXFLAGS) -o $@ $^; \
	fi

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) code dummy.cpp
