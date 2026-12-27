/*
 * (C) 2026 The University of Chicago
 *
 * See COPYRIGHT in top-level directory.
 */
#include <string>
#include <json-c/json.h>
#include <catch2/catch_test_macros.hpp>
#include <bedrock/Server.hpp>

static const char* bedrock_config = R"(
{
    "libraries": [ ")" ALPHA_BEDROCK_MODULE R"(" ],
    "providers": [
        {
            "type": "alpha",
            "name": "my_alpha_provider",
            "provider_id": 42,
            "config": { "resource": { "type": "dummy", "config": {} } }
        }
    ]
}
)";

TEST_CASE("Test Bedrock module", "[bedrock]") {

    // load the module and instantiate a provider
    bedrock::Server server("na+sm", bedrock_config);

    // get the configuration back, which queries the provider
    auto config = server.getCurrentConfig();
    auto root   = json_tokener_parse(config.c_str());
    REQUIRE(root != nullptr);
    struct json_object* type = nullptr;
    REQUIRE(json_pointer_get(root, "/providers/0/config/resource/type", &type) == 0);
    REQUIRE(std::string{json_object_get_string(type)} == "dummy");
    json_object_put(root);

    // shut down, which destroys the provider
    server.finalize();
}
