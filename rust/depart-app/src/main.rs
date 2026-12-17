fn main() {
    let price: u32 = 450;
    let dollars = price / 100;
    let cents = price % 100;

    println!("${dollars}.{cents}");
}
