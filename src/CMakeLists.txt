function(evc_add_module_library target_name)
    add_library(${target_name} STATIC)
    target_include_directories(${target_name} PUBLIC "${PROJECT_SOURCE_DIR}/src")
    target_compile_features(${target_name} PUBLIC cxx_std_23)
endfunction()

evc_add_module_library(evc_support)
target_sources(evc_support
    PRIVATE
        support/diag/diagnostic_engine.cpp
        support/source/source_file.cpp
)

evc_add_module_library(evc_frontend)
target_sources(evc_frontend
    PRIVATE
        frontend/scanner/scanner.cpp
        frontend/scanner/token.cpp
        frontend/parser/parser.cpp
        frontend/parser/parser_impl.cpp
)
target_link_libraries(evc_frontend PUBLIC evc_support)

evc_add_module_library(evc_sema)
target_sources(evc_sema
    PRIVATE
        sema/checker/checker.cpp
        sema/checker/error_message.cpp
        sema/checker/standard_environment.cpp
        sema/symbols/symbol_table.cpp
        sema/types/type_system.cpp
)
target_link_libraries(evc_sema PUBLIC evc_frontend)

evc_add_module_library(evc_ir)
target_sources(evc_ir
    PRIVATE
        ir/nodes/module.cpp
        ir/builder/module_builder.cpp
        ir/builder/module_builder_arrays.cpp
        ir/builder/module_builder_builtins.cpp
        ir/builder/module_builder_core.cpp
        ir/builder/module_builder_exprs.cpp
        ir/builder/module_builder_stmts.cpp
        ir/builder/module_builder_types.cpp
        ir/passes/pass_manager.cpp
)
target_link_libraries(evc_ir PUBLIC evc_frontend)

evc_add_module_library(evc_backend)
target_sources(evc_backend
    PRIVATE
        backend/jasmin/class_emitter.cpp
        backend/jasmin/descriptor.cpp
        backend/jasmin/frame.cpp
        backend/jasmin/jasmin_backend.cpp
        backend/jasmin/literal_emitter.cpp
        backend/jasmin/method_emitter.cpp
        backend/jasmin/opcode.cpp
        backend/vm/vm_backend.cpp
)
target_link_libraries(evc_backend PUBLIC evc_ir)

evc_add_module_library(evc_vm_runtime)
target_sources(evc_vm_runtime
    PRIVATE
        vm/runtime/runtime.cpp
)

add_executable(evc
    cli/evc_main.cpp
    cli/options.cpp
)
target_link_libraries(evc
    PRIVATE
        evc_support
        evc_frontend
        evc_sema
        evc_ir
        evc_backend
        evc_vm_runtime
)

if(BUILD_TESTING)
    add_test(NAME evc-help COMMAND evc --help)
    add_test(
        NAME evc-cli-jasmin-smoke
        COMMAND evc "${PROJECT_SOURCE_DIR}/tests/sample/programs/basic.vc"
    )
    add_test(
        NAME evc-cli-vm-unimplemented
        COMMAND evc --backend=vm "${PROJECT_SOURCE_DIR}/tests/sample/programs/basic.vc"
    )
    set_tests_properties(evc-cli-vm-unimplemented PROPERTIES WILL_FAIL true)
endif()
