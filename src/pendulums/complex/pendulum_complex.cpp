#include "pendulums/complex/pendulum_complex.h"

#include <cmath>

ComplexPendulum::ComplexPendulum()
{
    reset();
}

void ComplexPendulum::init(const std::vector<float> &l, const std::vector<float> &m, const std::vector<float>& initialStates)
{
    lengths = l;
    masses = m;
    state = initialStates;

    clearTrace();
}

void ComplexPendulum::reset(float theta, float omega)
{
    state = {theta, omega, theta, omega}; 
    clearTrace();
}

const sf::Color palette[] = {
    sf::Color::Red, 
    sf::Color::Cyan, 
    sf::Color::Magenta, 
    sf::Color::Green, 
    sf::Color::Yellow, 
    sf::Color(255, 128, 0)
};

void ComplexPendulum::draw(sf::RenderWindow &window)
{    
    size_t N = lengths.size();
    if(N < 2) return;
    sf::Vector2f posPrev = origin; 
    sf::Vector2f posCurr;

    for(size_t i = 0; i < N; ++i)
    {
        float theta = state[i * 2];
        sf::Vector2f offset(
            lengths[i] * std::sin(theta), 
            lengths[i] * std::cos(theta)
        );

        posCurr = posPrev + offset;
        sf::Vertex line[] = {{posPrev, sf::Color::White}, {posCurr, sf::Color::White}};
        window.draw(line, 2, sf::PrimitiveType::Lines);

        float m = masses[i];
        sf::CircleShape bob(m); bob.setOrigin({m, m}); bob.setPosition(posCurr); bob.setFillColor(palette[i % 6]);
        window.draw(bob);

        posPrev = posCurr;
    }

    window.draw(trace);
}

sf::Vector2f ComplexPendulum::getElbowPosition() const
{
    return {
        origin.x + (float)(lengths.front() * std::sin(state[0])),
        origin.y + (float)(lengths.front() * std::cos(state[0]))
    };
}

sf::Vector2f ComplexPendulum::getEndPosition() const
{
    sf::Vector2f pos = origin;
    for(size_t i = 0; i < lengths.size(); ++i)
    {
        float theta = state[i*2];
        pos.x += lengths[i] * std::sin(theta);
        pos.y += lengths[i] * std::cos(theta);
    }
    return pos;
}

std::vector<float> ComplexPendulum::derivative(const std::vector<float> &s)
{
    size_t N = masses.size();

    std::vector<std::vector<float>> M(N, std::vector<float>(N));
    std::vector<float> F(N);

    for(size_t i = 0; i < N; ++i)
    {
        float massSumI = getMassSum(i, i, masses);
        float L_i = lengths[i] / PHYS_SCALE;

        F[i] = -massSumI * g * L_i * std::sin(s[i*2]);

        for(size_t j = 0; j < N; ++j)
        {
            float theta_i = s[i*2];
            float theta_j = s[j*2];
            float omega_j = s[j*2 + 1];
            
            float L_j = lengths[j] / PHYS_SCALE;

            float massSumIJ = getMassSum(i, j, masses);

            M[i][j] = massSumIJ * L_i * L_j * std::cos(theta_i - theta_j);

            F[i] -= massSumIJ * L_i * L_j * std::sin(theta_i - theta_j) * (omega_j * omega_j);
        }
    }

    std::vector<float> alpha = solveLinearSystem(M, F);

    std::vector<float> result;
    result.reserve(s.size());

    for(size_t i = 0; i < N; ++i)
    {
        result.push_back(s[i*2 + 1]);
        result.push_back(alpha[i]);
    }

    return result;
}

float ComplexPendulum::getMassSum(size_t i, size_t j, const std::vector<float>& masses) {
    float sum = 0.0f;
    size_t start = std::max(i, j);
    for (size_t k = start; k < masses.size(); ++k) {
        sum += masses[k];
    }
    return sum;
}

std::vector<float> ComplexPendulum::solveLinearSystem(std::vector<std::vector<float>>& A, std::vector<float>& B)
{
    size_t n = B.size();

    for (size_t i = 0; i < n; ++i) {
        size_t pivot = i;
        for (size_t j = i + 1; j < n; ++j) {
            if (std::abs(A[j][i]) > std::abs(A[pivot][i])) pivot = j;
        }
        std::swap(A[i], A[pivot]);
        std::swap(B[i], B[pivot]);

        for (size_t j = i + 1; j < n; ++j) {
            float factor = A[j][i] / A[i][i];
            B[j] -= factor * B[i];
            for (size_t k = i; k < n; ++k) {
                A[j][k] -= factor * A[i][k];
            }
        }
    }

    std::vector<float> x(n);
    for (int i = n - 1; i >= 0; --i) {
        float sum = 0.0;
        for (size_t j = i + 1; j < n; ++j) {
            sum += A[i][j] * x[j];
        }
        x[i] = (B[i] - sum) / A[i][i];
    }
    return x;
}