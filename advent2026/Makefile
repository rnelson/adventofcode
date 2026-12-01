CXX=icpx
CXXFLAGS=-std=c++98 -Wall

SRCDIR=.
OBJDIR=.

BINNAME=advent
SOURCES:=$(wildcard $(SRCDIR)/*.cpp)
OBJECTS:=$(SOURCES:$(OBJDIR)/%.cpp=$(OBJDIR)/%.o)

$(BINNAME): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(BINNAME) $(OBJECTS)

$(OBJECTS): $(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -f $(BINNAME) $(OBJECTS)

all: $(BINNAME)
