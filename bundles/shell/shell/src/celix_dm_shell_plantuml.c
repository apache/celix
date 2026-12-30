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

#include <stdio.h>

#include "celix_array_list.h"
#include "celix_dm_info.h"
#include "celix_dm_shell_plantuml.h"

static const char* celix_dmShellPlantUml_getDependencyName(const celix_dm_service_dependency_info_t* dependency) {
    return dependency->serviceName == NULL ? "(any)" : dependency->serviceName;
}

static void celix_dmShellPlantUml_printComponents(FILE* out, const celix_array_list_t* infos) {
    int nofBundles = celix_arrayList_size(infos);
    for (int bundleIdx = 0; bundleIdx < nofBundles; ++bundleIdx) {
        const celix_dependency_manager_info_t* info = celix_arrayList_get(infos, bundleIdx);
        for (int cmpIdx = 0; cmpIdx < celix_arrayList_size(info->components); ++cmpIdx) {
            const celix_dm_component_info_t* compInfo = celix_arrayList_get(info->components, cmpIdx);
            fprintf(out, "class %s\n", compInfo->name);
            for (int interfIdx = 0; interfIdx < celix_arrayList_size(compInfo->interfaces); ++interfIdx) {
                const celix_dm_interface_info_t* intfInfo = celix_arrayList_get(compInfo->interfaces, interfIdx);
                fprintf(out, "interface %s\n", intfInfo->name);
            }
        }
    }
    for (int bundleIdx = 0; bundleIdx < nofBundles; ++bundleIdx) {
        const celix_dependency_manager_info_t* info = celix_arrayList_get(infos, bundleIdx);
        for (int cmpIdx = 0; cmpIdx < celix_arrayList_size(info->components); ++cmpIdx) {
            const celix_dm_component_info_t* compInfo = celix_arrayList_get(info->components, cmpIdx);
            for (int depIdx = 0; depIdx < celix_arrayList_size(compInfo->dependency_list); ++depIdx) {
                const celix_dm_service_dependency_info_t* dependency =
                    celix_arrayList_get(compInfo->dependency_list, depIdx);
                fprintf(out, "interface %s\n", celix_dmShellPlantUml_getDependencyName(dependency));
            }
        }
    }
    fprintf(out, "\n");
}

static void celix_dmShellPlantUml_printDependencies(FILE* out, const celix_array_list_t* infos) {
    int nofBundles = celix_arrayList_size(infos);
    for (int bundleIdx = 0; bundleIdx < nofBundles; ++bundleIdx) {
        const celix_dependency_manager_info_t* info = celix_arrayList_get(infos, bundleIdx);
        for (int cmpIdx = 0; cmpIdx < celix_arrayList_size(info->components); ++cmpIdx) {
            const celix_dm_component_info_t* compInfo = celix_arrayList_get(info->components, cmpIdx);
            for (int interfIdx = 0; interfIdx < celix_arrayList_size(compInfo->interfaces); ++interfIdx) {
                const celix_dm_interface_info_t* intfInfo = celix_arrayList_get(compInfo->interfaces, interfIdx);
                fprintf(out, "%s --|> %s\n", compInfo->name, intfInfo->name);
            }
            for (int depIdx = 0; depIdx < celix_arrayList_size(compInfo->dependency_list); ++depIdx) {
                const celix_dm_service_dependency_info_t* dependency =
                    celix_arrayList_get(compInfo->dependency_list, depIdx);
                const char* depName = celix_dmShellPlantUml_getDependencyName(dependency);
                if (dependency->required) {
                    if (dependency->available) {
                        fprintf(out, "%s *--> %s\n", compInfo->name, depName);
                    } else {
                        fprintf(out, "%s *..> %s\n", compInfo->name, depName);
                    }
                } else {
                    if (dependency->available) {
                        fprintf(out, "%s --> %s\n", compInfo->name, depName);
                    } else {
                        fprintf(out, "%s ..> %s\n", compInfo->name, depName);
                    }
                }
            }
        }
    }
}

void celix_dmShellPlantUml_print(FILE* outStream, celix_dependency_manager_t* dependencyManager) {
    celix_array_list_t* infos = celix_dependencyManager_createInfos(dependencyManager);

    fprintf(outStream, "@startuml\n");

    celix_dmShellPlantUml_printComponents(outStream, infos);
    celix_dmShellPlantUml_printDependencies(outStream, infos);

    fprintf(outStream, "@enduml\n");

    celix_arrayList_destroy(infos);
}
