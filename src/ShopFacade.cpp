#include "ShopFacade.h"

ShopFacade::ShopFacade(OrderManager::Limits limits)
    : orders_(limits), mediator_(inventory_, orders_, settings_) {}

int ShopFacade::addProduct(const Inventory::NewProduct& data) {
    return inventory_.addProduct(data);
}

void ShopFacade::setPrice(const std::string& warehouse, int id, Price price) {
    inventory_.getProduct(warehouse, id).setPrice(price);
}

void ShopFacade::changeQuantity(const std::string& warehouse, int id, int delta) {
    inventory_.getProduct(warehouse, id).changeQuantity(delta);
}

void ShopFacade::moveProduct(const std::string& source, int id, const std::string& destination) {
    inventory_.transferProduct(source, id, destination);
}

void ShopFacade::removeProduct(const std::string& warehouse, int id) {
    inventory_.removeProduct(warehouse, id);
}

const Order& ShopFacade::createOrder(const OrderMediator::Request& request) {
    return mediator_.createOrder(request);
}

void ShopFacade::confirmPayment(int id) {
    mediator_.confirmPayment(id);
}

void ShopFacade::cancelOrder(int id) {
    mediator_.cancelOrder(id);
}

void ShopFacade::shipOrder(int id) {
    mediator_.shipOrder(id);
}

void ShopFacade::confirmDelivery(int id) {
    mediator_.confirmDelivery(id);
}

const Inventory::Warehouses& ShopFacade::getWarehouses() const noexcept {
    return inventory_.getWarehouses();
}

const Warehouse& ShopFacade::getWarehouse(const std::string& name) const {
    return inventory_.getWarehouse(name);
}

const std::map<int, Order>& ShopFacade::getOrders() const noexcept {
    return orders_.getOrders();
}

const Order& ShopFacade::getOrder(int id) const {
    return orders_.getOrder(id);
}

std::vector<ShopSettings::DeliveryOption> ShopFacade::getDeliveries() const {
    return settings_.getDeliveries();
}

std::vector<std::string> ShopFacade::getPromotions() const {
    return settings_.getPromotions();
}

const Inventory::Factories& ShopFacade::getFactories() {
    return Inventory::getFactories();
}

OrderManager::Limits ShopFacade::getOrderLimits() const noexcept {
    return orders_.getLimits();
}

ShopFacade::Statistics ShopFacade::getStatistics() const {
    return {orders_.getTurnover(), orders_.getCustomerCount(), orders_.getActiveCount(),
            orders_.getPaymentCount(), orders_.getRefundCount()};
}

Price ShopFacade::getBonusBalance(const std::string& customer) const {
    return orders_.getBonusBalance(customer);
}

void ShopFacade::setDeliveryEnabled(const std::string& name, bool enabled) {
    settings_.setDeliveryEnabled(name, enabled);
}
