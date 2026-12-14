namespace image_processing {

class BinaryThreshold {
public:
    explicit constexpr BinaryThreshold(unsigned char threshold) : threshold_(threshold) {}

    [[nodiscard]] constexpr unsigned char applyToPixel(unsigned char pixel) const {
        // 与二值化的严格大于条件一致，等于阈值时仍输出黑色。
        return pixel > threshold_ ? 255 : 0;
    }

private:
    unsigned char threshold_;
};

constexpr BinaryThreshold FILTER{127};
static_assert(FILTER.applyToPixel(126) == 0);
static_assert(FILTER.applyToPixel(127) == 0);
static_assert(FILTER.applyToPixel(128) == 255);

}  // namespace image_processing

int main() {
    return image_processing::FILTER.applyToPixel(0);
}
