
CXXFLAGS = -std=c++23 -Wall
INCLUDEFILES = utils/*.cpp

define build_day
	$(eval $@_DAY_NAME = $(1))
	$(eval $@_INPUT = $(2))
	mkdir -p build
	${CXX} ${CXXFLAGS} ${LDFLAGS} -o build/${$@_DAY_NAME} ${$@_DAY_NAME}/${$@_DAY_NAME}.cpp ${INCLUDEFILES} -I utils
	build/${$@_DAY_NAME} ${$@_DAY_NAME}/${$@_INPUT}
endef

.PHONY: recompile

recompile:

day%: recompile
	@$(call build_day,$@,input.txt)

day%_test: recompile
	$(eval DAY_NAME=$(subst _test,,$@))
	@$(call build_day,${DAY_NAME},test.txt)

day%_test2: recompile
	$(eval DAY_NAME=$(subst _test2,,$@))
	@$(call build_day,${DAY_NAME},test2.txt)
