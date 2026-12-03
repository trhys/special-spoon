#include "TransformComp.h"
#include "Core/Application.h"

namespace Spoon
{
    void TransformComp::OnReflect()
    {
        ImGui::SeparatorText("Position");
        if (ImGui::DragFloat2("##Position", &iPos.x, 1.0f))
        {
            sf::Vector2f newPos = { iPos.x, iPos.y };
            m_Transform.setPosition(newPos);
        }
        if (ImGui::IsItemHovered())
        {
            ImGui::BeginTooltip();
            ImGui::Text("X: %s", std::to_string(m_Transform.getPosition().x).c_str());
            ImGui::Text("Y: %s", std::to_string(m_Transform.getPosition().y).c_str());
            ImGui::EndTooltip();
        }

        float tranScale[2] = { m_Transform.getScale().x, m_Transform.getScale().y };
        ImGui::SeparatorText("Scale");
        if (ImGui::SliderFloat2("##Scale", tranScale, -10.0f, 10.0f, "%.3f"))
        {
            sf::Vector2f newScale = { tranScale[0], tranScale[1] };
            iScale = newScale;
            m_Transform.setScale(newScale);
        }

        float degrees = m_Transform.getRotation().asDegrees();
        ImGui::SeparatorText("Rotation");
        if (ImGui::SliderFloat("##Rotation", &degrees, 0.0f, 360.0f, "%.3f"))
        {
            iRot = degrees;
            m_Transform.setRotation(sf::degrees(degrees));
        }

        ImGui::SeparatorText("Facing Direction");
        ImGui::Text("Angle: %.2f", m_Facing.m_Angle);
        ImGui::Text("Direction: %s", m_Facing.m_Direction);
    }

    void TransformComp::MoveTransform(const sf::Vector2f& worldMouse, bool beginDrag)
    {
        const WorldProjection& projection = Application::Get().GetRenderer().GetProjection();
        const sf::Vector2f logicalMouse = projection.ScreenToLogical(worldMouse);

        // keep the grab offset in logical space so the entity doesn't jump
        if (beginDrag || !dragging)
        {
            drag = GetPosition() - logicalMouse;
            dragging = true;
            return;
        }

        SetPosition(logicalMouse + drag);
        iPos = GetPosition();
        rect.setPosition(GetPosition());
    }

    void TransformComp::SetFacing(sf::Vector2f direction)
    {
        // get angle from direction vector
        const float angle = std::atan2(direction.y, direction.x) * 180.f / 3.14159265f;
        m_Facing.m_Angle = std::fmod(angle + 360.f, 360.f);
        m_Facing.UpdateDirection();
    }
}