/*
 * Licensed to the Apache Software Foundation (ASF) under one
 * or more contributor license agreements.  See the NOTICE file
 * distributed with this work for additional information
 * regarding copyright ownership.  The ASF licenses this file
 * to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance
 * with the License.  You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing,
 * software distributed under the License is distributed on an
 * "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY
 *  KIND, either express or implied.  See the License for the
 * specific language governing permissions and limitations
 * under the License.
 */

#ifndef CELIX_DM_SHELL_PLANTUML_H_
#define CELIX_DM_SHELL_PLANTUML_H_

#include <stdio.h>

#include "celix_dependency_manager.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Prints the dependency manager information as a PlantUML component diagram.
 *
 * The printed diagram contains all dependency manager components, their provided interfaces and
 * their service dependencies. The output can be rendered with PlantUML (see https://plantuml.com).
 *
 * Available service dependencies are printed as solid arrows and unavailable dependencies as dashed
 * arrows. Required dependencies are marked with a '*', optional dependencies without.
 *
 * @param outStream The output stream to print the PlantUML diagram to.
 * @param dependencyManager The dependency manager to print the information from.
 */
void celix_dmShellPlantUml_print(FILE* outStream, celix_dependency_manager_t* dependencyManager);

#ifdef __cplusplus
}
#endif

#endif /* CELIX_DM_SHELL_PLANTUML_H_ */
