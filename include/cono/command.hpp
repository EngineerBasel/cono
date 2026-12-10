#pragma once
#include "cono/command_parser.hpp"

void cono_init(const Command_Paramaters &paramaters);
void cono_build(const Command_Paramaters &paramaters);
void cono_clean(const Command_Paramaters &paramaters);
void cono_rebuild(const Command_Paramaters &paramaters);
void cono_help(const Command_Paramaters &paramaters);
void cono_version(const Command_Paramaters &paramaters);
void cono_update(const Command_Paramaters &paramaters);