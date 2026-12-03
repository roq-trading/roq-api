set(TARGET_NAME ${PROJECT_NAME}-include-cpp)

include(RoqAutogen)

set(TARGET_DIR ${CMAKE_INSTALL_INCLUDEDIR}/roq)

# schema

set(SCHEMA_ROQ
    action.json
    add_market.json
    add_routes.json
    bar.json
    batch.json
    batch_begin.json
    batch_end.json
    buffer_capacity.json
    cancel_all_orders.json
    cancel_all_orders_ack.json
    cancel_order.json
    cancel_quotes.json
    cancel_quotes_ack.json
    category.json
    connected.json
    connection_status.json
    control.json
    control_ack.json
    create_order.json
    custom_matrix.json
    custom_matrix_update.json
    custom_metrics.json
    custom_metrics_update.json
    data_source.json
    disconnected.json
    download_begin.json
    download_end.json
    encoding.json
    error.json
    exchange_symbol.json
    execution_instruction.json
    external_latency.json
    fill.json
    filter.json
    funds_update.json
    gateway_settings.json
    gateway_status.json
    handshake.json
    handshake_ack.json
    interval.json
    layer.json
    leg.json
    legs_update.json
    liquidity.json
    margin_mode.json
    market_by_order_update.json
    market_by_price_update.json
    market_segment_status.json
    market_status.json
    mass_quote.json
    mass_quote_ack.json
    mbo_update.json
    mbp_update.json
    measurement.json
    message_info.json
    modify_order.json
    option_type.json
    order_ack.json
    order_cancel_policy.json
    order_management.json
    order_status.json
    order_type.json
    order_update.json
    origin.json
    parameter.json
    parameters_update.json
    portfolio.json
    portfolio_update.json
    position.json
    position_effect.json
    position_update.json
    precision.json
    priority.json
    protocol.json
    quality_of_service.json
    quantity_type.json
    quote.json
    rate_limit.json
    rate_limit_trigger.json
    rate_limit_type.json
    rate_limits_update.json
    ready.json
    reference_data.json
    remove_routes.json
    request_id_type.json
    request_status.json
    request_type.json
    risk_limit.json
    risk_limits.json
    risk_limits_update.json
    route.json
    route_ack.json
    route_request_status.json
    routing.json
    security_type.json
    service_update.json
    side.json
    start.json
    state.json
    statistics.json
    statistics_type.json
    statistics_update.json
    stop.json
    strategy_update.json
    stream_status.json
    subscribe.json
    support_type.json
    tick_size_step.json
    time_in_force.json
    time_series_update.json
    timer.json
    top_of_book.json
    trade.json
    trade_condition.json
    trade_summary.json
    trade_type.json
    trade_update.json
    trading_status.json
    transport.json
    update_action.json
    update_reason.json
    update_type.json
    variant_type.json)

set(SOURCES ${SCHEMA_ROQ})

# configure

set(API_HPP ${CMAKE_BINARY_DIR}/${TARGET_DIR}/api.hpp)

configure_file("api.hpp.in" ${API_HPP} @ONLY)

# auto-generate

roq_autogen_hpp(
  OUTPUT
  AUTOGEN_HEADERS
  SOURCES
  ${SOURCES}
  NAMESPACE
  "roq"
  SCHEMA_LINK_DIR
  ${SCHEMA_LINK_DIR}
  TEMPLATE_DIR
  ${TEMPLATE_DIR}
  TEMPLATE_TYPE
  "api")

# target

add_custom_target(${TARGET_NAME} ALL DEPENDS ${AUTOGEN_HEADERS} ${GITIGNORE})

# install

install(FILES ${AUTOGEN_HEADERS} ${API_HPP} DESTINATION ${TARGET_DIR})
