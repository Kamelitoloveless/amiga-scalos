# $Date$
# $Revision$
#############################################################

.PHONY: __default_rule clean install nodebug \
	all_subdirs clean_subdirs install_subdirs nodebug_subdirs

__default_rule:	all

.SUFFIXES: .o

define run-cc
$(ECHO) "Compile $(notdir $<)"
	@$(MKDIR) -p $(OBJDIR)
$(CC) $(DEFINES) $(CFLAGS) -c $< -o $(OBJDIR)/$*.o
endef

$(OBJDIR):
	$(MKDIR) -p $(OBJDIR)

$(BINDIR):
	$(MKDIR) -p $(BINDIR)

#define run-cc-deps
#$(ECHO) "Compile $(notdir $<)"
#$(CC) $(DEFINES) $(CFLAGS) -c $< -o $(OBJDIR)/$*.o
#$(CC) -MM $(DEFINES) $(CFLAGS) -c $*.c -o $(OBJDIR)/$*.d
#$(FIXDEPS) $(OBJDIR)/$*.d
#endef

define build_subdir
$(MAKE) -s --directory=$(1) --file="makefile-new" TOPLEVEL="$(TOPLEVEL)" $(patsubst %_subdirs,%,$@);
endef

$(OBJDIR)/%.d :: %.c
	-@$(ECHO) "Update dependencies for $<"; \
	$(MKDIR) -p $(OBJDIR); \
	set -e; rm -f $@; \
	$(CC) -MM $(DEFINES) $(CFLAGS) $< > $@.$$$$; \
	sed 's,\($*\)\.o[ :]*,$(OBJDIR)/\1.o $@ : ,g' < $@.$$$$ > $@; \
	rm -f $@.$$$$


$(OBJDIR)/%.d :: %.c | $(OBJDIR)


$(OBJDIR)/%.o: %.c | $(OBJDIR)
	@$(run-cc)
	
$(OBJDIR)/%.o : %.asm | $(OBJDIR)
	@$(ECHO) "Assemble $<"
	@$(AS) $(ASFLAGS) $< TO $(OBJDIR)/$*.obj
	@hunk2aout $(OBJDIR)/$*.obj >/dev/null
	@mv obj.0000.* $@

$(OBJDIR)/%.o : %.s | $(OBJDIR)
	@$(ECHO) "Assemble $<"
	@$(AS) $(ASFLAGS) $< TO $(OBJDIR)/$*.obj
	@hunk2aout $(OBJDIR)/$*.obj >/dev/null
	@mv obj.0000.* $@

nodebug:
	-@splat -s -o "d2(" "d1(" "#?.c"

all_subdirs:
	@find $(TOPLEVEL) -mindepth 2 -type f -name makefile-new -exec dirname {} \; | sort -u | while IFS= read -r dir; do \
		$(MKDIR) -p "$$dir/$(OBJDIR)" "$$dir/$(BINDIR)"; \
	done
	@set -e; $(foreach subdir,$(SUBDIRS),$(call build_subdir,$(subdir)))

clean_subdirs install_subdirs nodebug_subdirs:
	@set -e; $(foreach subdir,$(SUBDIRS),$(call build_subdir,$(subdir)))

